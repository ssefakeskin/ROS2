"""İlkel (primitive) tipli mesajlar — minros std_msgs portu.

Wire formatı little-endian'dır (struct '<' kullanılır).
"""

import struct

from ..msg_base import MsgBase


class UInt8(MsgBase):
    SIZE = 1
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x00  # std_msgs-yerel: UINT8

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<B", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<B", buf)


class Int8(MsgBase):
    SIZE = 1
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x01  # std_msgs-yerel: INT8

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<b", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<b", buf)


class Bool(MsgBase):
    SIZE = 1
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x02  # std_msgs-yerel: BOOL

    def __init__(self, value: bool = False):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<B", 1 if self.value else 0)

    def _deserialize(self, buf: bytes) -> None:
        self.value = buf[0] != 0


class UInt16(MsgBase):
    SIZE = 2
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x03  # std_msgs-yerel: UINT16

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<H", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<H", buf)


class Int16(MsgBase):
    SIZE = 2
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x04  # std_msgs-yerel: INT16

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<h", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<h", buf)


class UInt32(MsgBase):
    SIZE = 4
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x05  # std_msgs-yerel: UINT32

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<I", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<I", buf)


class Int32(MsgBase):
    SIZE = 4
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x06  # std_msgs-yerel: INT32

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<i", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<i", buf)


class Float32(MsgBase):
    SIZE = 4
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x07  # std_msgs-yerel: FLOAT32

    def __init__(self, value: float = 0.0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<f", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<f", buf)


class UInt64(MsgBase):
    SIZE = 8
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x08  # std_msgs-yerel: UINT64

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<Q", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<Q", buf)


class Int64(MsgBase):
    SIZE = 8
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x09  # std_msgs-yerel: INT64

    def __init__(self, value: int = 0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<q", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<q", buf)


class Float64(MsgBase):
    SIZE = 8
    FAMILY_ID = 0x00  # std_msgs ailesi
    TYPE_ID = 0x0A  # std_msgs-yerel: FLOAT64

    def __init__(self, value: float = 0.0):
        self.value = value

    def _serialize(self) -> bytes:
        return struct.pack("<d", self.value)

    def _deserialize(self, buf: bytes) -> None:
        (self.value,) = struct.unpack_from("<d", buf)
