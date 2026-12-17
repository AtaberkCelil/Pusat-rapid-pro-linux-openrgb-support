#!/usr/bin/env python3
"""
Monster Pusat Rapid Pro - low level protocol helper.

HID vendor interface, usage page 0xFF1C / usage 0x0092.
  report id 4 @ byte 0, checksum LE @ 1..2, cmd @ 3, size @ 4,
  offset LE @ 5..6, status @ 7, payload @ 8..63 (max 56 bytes).
"""

import os
import struct
import time

DEV = "/dev/hidraw1"

CMD_BEGIN = 0x01
CMD_END = 0x02
CMD_READ_CONFIG = 0x05
CMD_WRITE_CONFIG = 0x06
CMD_READ_CUSTOM = 0x09
CMD_WRITE_CUSTOM = 0x0B
CMD_READ_KEY_MAP = 0x1B

CONFIG_SIZE = 34

COLORS = {
    "red":     (0xFF, 0x00, 0x00),
    "green":   (0x00, 0xFF, 0x00),
    "blue":    (0x00, 0x00, 0xFF),
    "magenta": (0xFF, 0x00, 0xFF),
    "cyan":    (0x00, 0xFF, 0xFF),
    "yellow":  (0xFF, 0xFF, 0x00),
    "white":   (0xFF, 0xFF, 0xFF),
    "orange":  (0xFF, 0x80, 0x00),
    "purple":  (0x80, 0x00, 0xFF),
    "off":     (0x00, 0x00, 0x00),
}


def hid_path():
    import glob
    import os

    for path in sorted(glob.glob("/dev/hidraw*")):
        name = os.path.basename(path)
        uevent = "/sys/class/hidraw/%s/device/uevent" % name

        try:
            with open(uevent, "r") as handle:
                info = handle.read()
        except OSError:
            continue

        if "v00000C45p00008501" not in info:
            continue

        try:
            with open("/sys/class/hidraw/%s/device/report_descriptor" % name, "rb") as handle:
                descriptor = handle.read()
        except OSError:
            continue

        # Vendor interface: usage page 0xFF1C, usage 0x0092, report id 4.
        if b"\x06\x1c\xff\x09\x92" in descriptor:
            return path

    raise RuntimeError("Pusat Rapid Pro vendor hidraw not found")


def _fd():
    import os

    return os.open(hid_path(), os.O_RDWR)


def query(fd, cmd, offset=0, payload=b"", read=False, size=None):
    if size is None:
        size = len(payload)

    buf = bytearray(64)
    buf[0] = 0x04
    buf[3] = cmd
    buf[4] = size
    buf[5] = offset & 0xFF
    buf[6] = (offset >> 8) & 0xFF
    if payload:
        buf[8:8 + len(payload)] = payload

    chksum = sum(buf[3:64]) & 0xFFFF
    buf[1] = chksum & 0xFF
    buf[2] = (chksum >> 8) & 0xFF

    os.write(fd, bytes(buf))

    resp = bytearray(64)
    deadline = time.time() + 5.0

    while True:
        if time.time() > deadline:
            raise IOError("timeout waiting for cmd 0x%02X" % cmd)

        # A hidraw read returns exactly one report.  The composite device
        # also emits short live reports on other report IDs, so they are
        # read and discarded here.
        data = os.read(fd, 64)

        if len(data) != 64:
            continue

        if data[0] != 0x04:
            continue

        if data[3] != cmd:
            continue

        resp = bytearray(data)
        break

    status = resp[7]
    if status != 0:
        raise IOError("status 0x%02X for cmd 0x%02X" % (status, cmd))

    got_size = resp[4]
    return bytes(resp[8:8 + got_size]) if read else b""


def write_all(fd, cmd, offset, data):
    while data:
        chunk = data[:56]
        query(fd, cmd, offset, chunk)
        offset += len(chunk)
        data = data[len(chunk):]


def read_all(fd, cmd, offset, size):
    out = b""
    while size > 0:
        n = min(size, 56)
        out += query(fd, cmd, offset, b"", read=True, size=n)
        offset += n
        size -= n
    return out


def read_config(fd):
    return read_all(fd, CMD_READ_CONFIG, 0, CONFIG_SIZE)


def write_config(fd, blob):
    query(fd, CMD_BEGIN)
    write_all(fd, CMD_WRITE_CONFIG, 0, blob)
    query(fd, CMD_END)


def begin(fd):
    query(fd, CMD_BEGIN)


def end(fd):
    query(fd, CMD_END)


def write_slots(fd, colors):
    """colors: dict slot -> (r, g, b)"""
    buf = bytearray(126 * 3)
    for slot, (r, g, b) in colors.items():
        buf[slot * 3 + 0] = r
        buf[slot * 3 + 1] = g
        buf[slot * 3 + 2] = b

    begin(fd)
    write_all(fd, CMD_WRITE_CUSTOM, 0, bytes(buf))
    end(fd)


def set_mode_custom(fd):
    cfg = bytearray(read_config(fd))
    cfg[1] = 0x14
    cfg[2] = 0x05
    cfg[3] = 0x03
    cfg[4] = 0x00
    cfg[5] = 0x00
    cfg[6] = cfg[7] = cfg[8] = 0x00
    cfg[9] = 0x00
    cfg[0x12] = 0x00
    cfg[0x1A] = 0x00
    write_config(fd, bytes(cfg))


def write_groups(fd, groups):
    """groups: dict color name -> list of slots"""
    colors = {}
    for name, slots in groups.items():
        rgb = COLORS[name]
        for slot in slots:
            colors[slot] = rgb
    write_slots(fd, colors)


def probe(fd, slots, color="red"):
    write_groups(fd, {color: slots})


if __name__ == "__main__":
    fd = _fd()
    print("device:", hid_path())
    print("config:", read_config(fd).hex(" "))
