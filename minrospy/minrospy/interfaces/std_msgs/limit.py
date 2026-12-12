"""Limit — alt/üst sınır çifti (min, max, float32). 8 byte. Wire formatı little-endian."""

import struct

from ..msg_base import MsgBase


class Limit(MsgBase):
    SIZE = 8  # 2 * 4
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x0B  # std_msgs-yerel: LIMIT

    def __init__(self, min: float = 0.0, max: float = 0.0):
        self.min = min
        self.max = max

    def _serialize(self) -> bytes:
        return struct.pack("<2f", self.min, self.max)

    def _deserialize(self, buf: bytes) -> None:
        self.min, self.max = struct.unpack_from("<2f", buf)
