"""PanTilt — pan/tilt açı çifti (radyan, float32). 8 byte. Wire formatı little-endian."""

import struct

from ..msg_base import MsgBase


class PanTilt(MsgBase):
    SIZE = 8  # 2 * 4
    FAMILY_ID = 0x01  # geometry_msgs ailesi
    TYPE_ID = 0x03  # geometry_msgs-yerel: PAN_TILT

    def __init__(self, pan: float = 0.0, tilt: float = 0.0):
        self.pan = pan
        self.tilt = tilt

    def _serialize(self) -> bytes:
        return struct.pack("<2f", self.pan, self.tilt)

    def _deserialize(self, buf: bytes) -> None:
        self.pan, self.tilt = struct.unpack_from("<2f", buf)
