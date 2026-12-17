"""Provider boundary for PCM voice turns. Authentication lives at the caller."""
import asyncio
from dataclasses import dataclass
from typing import Protocol

PCM_BYTES_PER_SECOND = 16000 * 2
MAX_INPUT_BYTES = 30 * PCM_BYTES_PER_SECOND
MAX_OUTPUT_BYTES = 60 * PCM_BYTES_PER_SECOND
MAX_HISTORY_ITEMS = 8
MAX_TEXT_CHARS = 1024


class ContractError(ValueError):
    pass


@dataclass(frozen=True)
class Turn:
    pcm16le: bytes
    history: tuple[str, ...] = ()


@dataclass(frozen=True)
class Reply:
    text: str
    pcm16le: bytes


class Provider(Protocol):
    async def respond(self, turn: Turn) -> Reply:
        """Return mono PCM16LE at 16 kHz. Honor cooperative cancellation."""
        ...


def valid_pcm(pcm: bytes, maximum: int) -> bool:
    return isinstance(pcm, bytes) and 0 < len(pcm) <= maximum and len(pcm) % 2 == 0


class VoiceAdapter:
    def __init__(self, provider: Provider, timeout_s: float = 30):
        if not 0 < timeout_s <= 30:
            raise ValueError("timeout must be in (0, 30] seconds")
        self._provider = provider
        self._timeout_s = timeout_s

    async def respond(self, turn: Turn) -> Reply:
        if not valid_pcm(turn.pcm16le, MAX_INPUT_BYTES):
            raise ContractError("invalid input PCM")
        if (not isinstance(turn.history, tuple) or len(turn.history) > MAX_HISTORY_ITEMS
                or any(not isinstance(item, str) or len(item) > MAX_TEXT_CHARS
                       for item in turn.history)):
            raise ContractError("invalid history")
        reply = await asyncio.wait_for(self._provider.respond(turn), self._timeout_s)
        if (not isinstance(reply, Reply) or not isinstance(reply.text, str)
                or not reply.text.strip() or len(reply.text) > MAX_TEXT_CHARS
                or not valid_pcm(reply.pcm16le, MAX_OUTPUT_BYTES)):
            raise ContractError("invalid provider response")
        return reply


class MockProvider:
    """Deterministic fixture. Does not recognize speech or synthesize audio."""
    async def respond(self, turn: Turn) -> Reply:
        return Reply("Phản hồi kiểm thử Guardian", bytes(3200))
