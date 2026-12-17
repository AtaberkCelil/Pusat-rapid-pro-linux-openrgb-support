#!/usr/bin/env python3
"""
Monster Pusat Rapid Pro - standalone lighting control tool.

Works without OpenRGB.  Requires write access to the keyboard's vendor
HID interface, usually /dev/hidraw8.

Usage:
    pusat_rgb.py list
    pusat_rgb.py solid <RRGGBB>
    pusat_rgb.py rowcolours
    pusat_rgb.py effect <name> [RRGGBB]
    pusat_rgb.py slots <slot> [slot ...]
    pusat_rgb.py restore
"""

import argparse
import glob
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import pusat_proto as proto

try:
    import pusat_layout as layout
except ImportError:
    layout = None


EFFECTS = {
    "corrugated": 0x01,
    "wave": 0x01,
    "cloud": 0x02,
    "serpentine": 0x03,
    "vortex": 0x03,
    "spectrum": 0x04,
    "mix": 0x04,
    "breath": 0x05,
    "normal": 0x06,
    "static": 0x06,
    "reaction": 0x07,
    "ripples": 0x08,
    "stone": 0x08,
    "traverse": 0x09,
    "stars": 0x0A,
    "flowers": 0x0A,
    "firework": 0x0B,
    "roll": 0x0C,
    "wavebar": 0x0D,
    "cartoon": 0x0E,
    "rain": 0x0F,
    "scan": 0x10,
    "surmount": 0x11,
    "speed": 0x12,
    "direct": 0x14,
    "custom": 0x14,
}

ROW_COLOURS = {
    "red": (0xFF, 0x00, 0x00),
    "green": (0x00, 0xFF, 0x00),
    "blue": (0x00, 0x00, 0xFF),
    "magenta": (0xFF, 0x00, 0xFF),
    "cyan": (0x00, 0xFF, 0xFF),
    "yellow": (0xFF, 0xFF, 0x00),
    "white": (0xFF, 0xFF, 0xFF),
}


def parse_rgb(value):
    value = value.strip().lstrip("#")
    if len(value) != 6:
        raise argparse.ArgumentTypeError("colour must be RRGGBB")
    return (int(value[0:2], 16), int(value[2:4], 16), int(value[4:6], 16))


def live_slots():
    if layout is None:
        return list(range(126))

    return list(layout.LED_SLOTS)


def cmd_list(fd):
    cfg = proto.read_config(fd)
    print("device:    %s" % proto.hid_path())
    print("mode:      0x%02X" % cfg[1])
    print("brightness: %d" % cfg[2])
    print("speed:     %d" % cfg[3])
    print("direction: 0x%02X" % cfg[4])
    print("random:    %s" % ("yes" if cfg[5] else "no"))
    print("colour:    %02X%02X%02X" % (cfg[6], cfg[7], cfg[8]))

    if layout is not None:
        print("\nkeys (%d):" % len(layout.LED_NAMES))
        for index, (name, slot) in enumerate(zip(layout.LED_NAMES, layout.LED_SLOTS)):
            print("  %3d  slot %3d  %s" % (index, slot, name.replace("KEY_EN_", "").replace("KEY_TR_", "TR:")))


def cmd_solid(fd, rgb):
    proto.set_mode_custom(fd)
    proto.write_slots(fd, {slot: rgb for slot in live_slots()})
    print("solid %02X%02X%02X applied to %d keys" % (rgb[0], rgb[1], rgb[2], len(live_slots())))


def cmd_rowcolours(fd):
    if layout is None:
        print("pusat_layout.py is required for this command", file=sys.stderr)
        return 1

    proto.set_mode_custom(fd)

    groups = {}
    for name, row in zip(ROW_COLOURS, layout.ROWS):
        groups[name] = [slot for (slot, _n, _c) in row]

    proto.write_groups(fd, groups)
    print("row colours applied")
    return 0


def cmd_effect(fd, name, rgb):
    key = name.lower().replace(" ", "").replace("_", "")
    if key not in EFFECTS:
        print("unknown effect '%s'" % name, file=sys.stderr)
        print("available: %s" % ", ".join(sorted(EFFECTS)), file=sys.stderr)
        return 1

    mode = EFFECTS[key]

    cfg = bytearray(proto.read_config(fd))
    cfg[1] = mode
    cfg[2] = 0x05
    cfg[3] = 0x03
    cfg[4] = 0x00
    cfg[5] = 0x00
    cfg[6], cfg[7], cfg[8] = rgb if rgb else (0x00, 0xFF, 0x00)
    cfg[9] = 0x00
    cfg[0x12] = 0x00
    cfg[0x1A] = 0x00
    proto.write_config(fd, bytes(cfg))
    print("effect '%s' (0x%02X) requested" % (name, mode))
    return 0


def cmd_slots(fd, slots):
    proto.set_mode_custom(fd)
    colours = {}
    for index, slot in enumerate(slots):
        colours[slot] = ROW_COLOURS[list(ROW_COLOURS)[index % len(ROW_COLOURS)]]
    proto.write_groups(fd, {})
    proto.write_slots(fd, colours)
    print("wrote %d slots: %s" % (len(slots), ", ".join(str(s) for s in slots)))
    return 0


def cmd_restore(fd):
    cfg = bytearray(proto.read_config(fd))
    cfg[1] = 0x01
    cfg[2] = 0x05
    cfg[3] = 0x04
    cfg[4] = 0x00
    cfg[5] = 0x00
    cfg[6] = cfg[7] = cfg[8] = 0xFF
    proto.write_config(fd, bytes(cfg))
    print("restored default effect (wave, brightness 5, speed 4)")
    return 0


def main():
    parser = argparse.ArgumentParser(description="Monster Pusat Rapid Pro lighting control")
    sub = parser.add_subparsers(dest="command", required=True)

    sub.add_parser("list", help="show device status and key map")

    solid = sub.add_parser("solid", help="paint every key in one colour")
    solid.add_argument("colour", type=parse_rgb)

    sub.add_parser("rowcolours", help="paint each keyboard row in a different colour")

    effect = sub.add_parser("effect", help="run a hardware effect")
    effect.add_argument("name")
    effect.add_argument("colour", nargs="?", type=parse_rgb)

    slots = sub.add_parser("slots", help="paint specific firmware slots")
    slots.add_argument("slots", nargs="+", type=int)

    sub.add_parser("restore", help="restore the default effect")

    args = parser.parse_args()

    try:
        fd = proto._fd()
    except Exception as exc:
        print("cannot open the keyboard: %s" % exc, file=sys.stderr)
        print("try running with sudo", file=sys.stderr)
        return 1

    try:
        if args.command == "list":
            cmd_list(fd)
        elif args.command == "solid":
            cmd_solid(fd, args.colour)
        elif args.command == "rowcolours":
            return cmd_rowcolours(fd)
        elif args.command == "effect":
            return cmd_effect(fd, args.name, args.colour)
        elif args.command == "slots":
            return cmd_slots(fd, args.slots)
        elif args.command == "restore":
            return cmd_restore(fd)
    except Exception as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
