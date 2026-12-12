"""PidConfig — PID kontrolör tam konfigürasyonu (gains, output_limit,
integral_limit, derivative_filter_coefficient, error_epsilon). 36 byte.
Wire formatı little-endian.
"""

import struct

from ..msg_base import MsgBase
from ..std_msgs.limit import Limit
from .pid_gains import PidGains


class PidConfig(MsgBase):
    SIZE = PidGains.SIZE + 2 * Limit.SIZE + 8  # 12 + 8 + 8 + 4 + 4 = 36
    FAMILY_ID = 0x02  # control_msgs ailesi
    TYPE_ID = 0x01  # control_msgs-yerel: PID_CONFIG

    def __init__(
        self,
        gains: PidGains | None = None,
        output_limit: Limit | None = None,
        integral_limit: Limit | None = None,
        derivative_filter_coefficient: float = 0.0,
        error_epsilon: float = 0.0,
    ):
        self.gains = gains if gains is not None else PidGains()
        self.output_limit = output_limit if output_limit is not None else Limit()
        self.integral_limit = integral_limit if integral_limit is not None else Limit()
        self.derivative_filter_coefficient = derivative_filter_coefficient
        self.error_epsilon = error_epsilon

    def _serialize(self) -> bytes:
        return (
            self.gains.to_bytes()
            + self.output_limit.to_bytes()
            + self.integral_limit.to_bytes()
            + struct.pack("<2f", self.derivative_filter_coefficient, self.error_epsilon)
        )

    def _deserialize(self, buf: bytes) -> None:
        off = 0
        self.gains = PidGains.from_bytes(buf[off : off + PidGains.SIZE])
        off += PidGains.SIZE
        self.output_limit = Limit.from_bytes(buf[off : off + Limit.SIZE])
        off += Limit.SIZE
        self.integral_limit = Limit.from_bytes(buf[off : off + Limit.SIZE])
        off += Limit.SIZE
        self.derivative_filter_coefficient, self.error_epsilon = struct.unpack_from(
            "<2f", buf, off
        )
