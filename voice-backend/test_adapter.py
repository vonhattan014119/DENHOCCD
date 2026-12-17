import asyncio
import unittest

from adapter import (
    MAX_HISTORY_ITEMS, MAX_INPUT_BYTES, MAX_OUTPUT_BYTES,
    ContractError, MockProvider, Reply, Turn, VoiceAdapter,
)


class SlowProvider:
    def __init__(self):
        self.started = asyncio.Event()
        self.stopped = asyncio.Event()

    async def respond(self, turn):
        try:
            self.started.set()
            await asyncio.Future()
        finally:
            self.stopped.set()


class AdapterTests(unittest.IsolatedAsyncioTestCase):
    async def test_nominal(self):
        reply = await VoiceAdapter(MockProvider()).respond(Turn(b"\0\0", ("Chào",)))
        self.assertEqual(reply.text, "Phản hồi kiểm thử Guardian")
        self.assertEqual(len(reply.pcm16le), 3200)

    async def test_input_limits(self):
        adapter = VoiceAdapter(MockProvider())
        scenarios = [
            Turn(b""), Turn(b"\0"), Turn(bytes(MAX_INPUT_BYTES + 2)),
            Turn(b"\0\0", ("x",) * (MAX_HISTORY_ITEMS + 1)),
            Turn(b"\0\0", ("x" * 1025,)),
        ]
        for turn in scenarios:
            with self.assertRaises(ContractError):
                await adapter.respond(turn)

    async def test_bad_provider_reply(self):
        class BadProvider:
            async def respond(self, turn):
                return Reply("mock", bytes(MAX_OUTPUT_BYTES + 2))

        with self.assertRaises(ContractError):
            await VoiceAdapter(BadProvider()).respond(Turn(b"\0\0"))

    async def test_timeout(self):
        provider = SlowProvider()
        with self.assertRaises(TimeoutError):
            await VoiceAdapter(provider, timeout_s=0.05).respond(Turn(b"\0\0"))
        self.assertTrue(provider.stopped.is_set())

    async def test_cancellation(self):
        provider = SlowProvider()
        task = asyncio.create_task(VoiceAdapter(provider).respond(Turn(b"\0\0")))
        await asyncio.wait_for(provider.started.wait(), 1)
        task.cancel()
        with self.assertRaises(asyncio.CancelledError):
            await task
        self.assertTrue(provider.stopped.is_set())

    async def test_provider_offline(self):
        class OfflineProvider:
            async def respond(self, turn):
                raise ConnectionError("provider offline")

        with self.assertRaises(ConnectionError):
            await VoiceAdapter(OfflineProvider()).respond(Turn(b"\0\0"))
