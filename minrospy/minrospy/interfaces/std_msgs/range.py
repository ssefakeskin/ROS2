"""Range — alt/üst sınır çifti (a, b, float32). 8 byte. Wire formatı little-endian."""

import struct

from ..msg_base import MsgBase


class Range(MsgBase):
    SIZE = 8  # 2 * 4
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x0C  # std_msgs-yerel: RANGE

    def __init__(self, a: float = 0.0, b: float = 0.0):
        self.a = a
        self.b = b

    def _serialize(self) -> bytes:
        return struct.pack("<2f", self.a, self.b)

    def _deserialize(self, buf: bytes) -> None:
        self.a, self.b = struct.unpack_from("<2f", buf)
