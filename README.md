# Monster Pusat Rapid Pro — Linux / OpenRGB Support

Native RGB control for the **Monster Pusat Rapid Pro** keyboard on Linux.

This repository contains a complete OpenRGB driver plus a standalone
command line tool, so the keyboard can be used with OpenRGB without any
patched kernel driver or Windows software.

| | |
|---|---|
| Vendor / Product | `0C45:8501` (SONiX USB DEVICE) |
| HID interface | usage page `0xFF1C`, usage `0x0092` (vendor) |
| Kernel device | `/dev/hidraw8` on this machine |
| Layout | Turkish Q, tenkeyless (TKL), 89 backlit keys |
| Status | Direct per-LED mode and all 18 hardware effects verified |

---

## Features

* **Direct mode** — true per-key RGB, exactly like a natively supported board.
* **All 18 OEM hardware effects** — Corrugated, Cloud, Serpentine, Spectrum,
  Breath, Normal, Reaction, Ripples, Traverse, Stars, Flowers, Roll, Wave Bar,
  Cartoon, Rain, Scan, Surmount and Speed, with brightness, speed and direction
  controls.
* **Correct Turkish key names** — `ı`, `ğ`, `ü`, `ş`, `İ`, `ö`, `ç` and the
  dedicated `<` key are labelled correctly instead of being shown as US keys.
* **Standalone tool** — control the lighting without running the OpenRGB GUI.

---

## Installation

### Option A — OpenRGB driver (recommended)

1. Clone [OpenRGB](https://github.com/OpenRGB/OpenRGB).
2. Copy the `driver/` directory into `Controllers/EVisionKeyboardController/`:

   ```sh
   cp -r driver/PusatRapidProController \
       OpenRGB/Controllers/EVisionKeyboardController/
   ```

3. Add the Turkish key names to the OpenRGB core. The patch is in
   [`docs/openrgb-key-names.patch`](docs/openrgb-key-names.patch):

   ```sh
   cd OpenRGB
   patch -p1 < ../docs/openrgb-key-names.patch
   ```

   The driver also compiles without this patch — it simply falls back to
   generic key names for the Turkish letters.

4. Build and install:

   ```sh
   cd OpenRGB
   qmake6 OpenRGB.pro
   make -j"$(nproc)"
   sudo make install
   ```

### Option B — standalone tool only

```sh
git clone https://github.com/AtaberkCelil/Pusat-rapid-pro-linux-openrgb-support.git
cd Pusat-rapid-pro-linux-openrgb-support/scripts
chmod +x pusat_rgb.py
```

The keyboard's vendor HID node must be writable. On most systems:

```sh
sudo chmod 0666 /dev/hidraw8
```

For a permanent fix, create a udev rule:

```sh
echo 'KERNEL=="hidraw8", ATTRS{idVendor}=="0c45", ATTRS{idProduct}=="8501", MODE="0666"' \
  | sudo tee /etc/udev/rules.d/99-pusat-rapid-pro.rules
sudo udevadm control --reload-rules && sudo udevadm trigger
```

---

## Usage

### OpenRGB GUI

Start OpenRGB, select **Monster Pusat Rapid Pro**, pick the **Direct** mode
and paint each key individually, or choose any of the hardware effects.

### Command line (OpenRGB)

```sh
# list detected devices
openrgb --list-devices

# paint every key red in Direct mode
openrgb -d 0 -m Direct -c ff0000

# run a hardware effect
openrgb -d 0 -m Cloud -c 00ff00

# per-LED colours (one colour per key, in key order)
openrgb -d 0 -m Direct -c ff0000,00ff00,0000ff
```

### Standalone tool

```sh
# show device status and the full key map
./pusat_rgb.py list

# paint everything one colour
./pusat_rgb.py solid ff0000

# paint each keyboard row a different colour (handy for verifying the layout)
./pusat_rgb.py rowcolours

# run a hardware effect
./pusat_rgb.py effect cloud 00ff00

# paint individual firmware slots
./pusat_rgb.py slots 93 94 96

# restore the default effect
./pusat_rgb.py restore
```

---

## Key map

The firmware does **not** address the LEDs in physical order. It uses a
logical grid of **21 columns × 6 rows**, so a key's firmware slot number is:

```
slot = row * 21 + column
```

The board itself is a Turkish Q tenkeyless layout with 89 lit keys. The
mapping below was confirmed key by key by lighting individual firmware slots
and reading the legends off the keycaps.

### Row 0 — function row (16 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 0 | Esc | | 5 | F5 | | 10 | F10 |
| 1 | F1 | | 6 | F6 | | 11 | F11 |
| 2 | F2 | | 7 | F7 | | 12 | F12 |
| 3 | F3 | | 8 | F8 | | 14 | Print Screen |
| 4 | F4 | | 9 | F9 | | 15 | Scroll Lock |
| | | | | | | 16 | Pause / Break |

### Row 1 — number row (17 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 21 | `` ` `` | | 29 | 8 | | 35 | Insert |
| 22 | 1 | | 30 | 9 | | 36 | Home |
| 23 | 2 | | 31 | 0 | | 37 | Page Up |
| 24 | 3 | | 32 | - | | | |
| 25 | 4 | | 33 | = | | | |
| 26 | 5 | | 34 | Backspace | | | |
| 27 | 6 | | | | | | |
| 28 | 7 | | | | | | |

### Row 2 — QWERTY row (16 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 42 | Tab | | 48 | Y | | 54 | Ü |
| 43 | Q | | 49 | U | | 56 | Delete |
| 44 | W | | 50 | ı | | 57 | End |
| 45 | E | | 51 | O | | 58 | Page Down |
| 46 | R | | 52 | P | | | |
| 47 | T | | 53 | Ğ | | | |
| | | | | | | | |

### Row 3 — home row (14 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 63 | Caps Lock | | 68 | G | | 73 | Ş |
| 64 | A | | 69 | H | | 74 | İ |
| 65 | S | | 70 | J | | 75 | `,` |
| 66 | D | | 71 | K | | 76 | Enter (ISO) |
| 67 | F | | 72 | L | | | |

### Row 4 — shift row (15 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 84 | Left Shift | | 89 | V | | 95 | `.` |
| 85 | `<` | | 90 | B | | 96 | `/` |
| 86 | Z | | 91 | N | | 97 | Right Shift |
| 87 | X | | 92 | M | | 99 | Up Arrow |
| 88 | C | | 93 | Ö | | | |
| | | | 94 | Ç | | | |

### Row 5 — bottom row (11 keys)

| Slot | Key | | Slot | Key | | Slot | Key |
|---|---|---|---|---|---|---|---|
| 105 | Left Ctrl | | 109 | Right Alt | | 119 | Left Arrow |
| 106 | Left Win | | 110 | Fn | | 120 | Down Arrow |
| 107 | Left Alt | | 111 | Menu | | 121 | Right Arrow |
| 108 | Space | | 113 | Right Ctrl | | | |

### Slots with no LED

The firmware exposes 126 slots. The 23 slots listed below have no physical
LED on this board — they belong to a numeric keypad and other layouts the
firmware supports but this TKL model does not have.

```
17-20, 38-41, 55, 59-62, 77-79, 83, 98, 100-104, 112, 114-118, 122-125
```

---

## Protocol notes

All packets are 64 bytes with report ID `4`.

| Offset | Size | Meaning |
|---|---|---|
| 0 | 1 | Report ID (`0x04`) |
| 1 | 2 | Request checksum, little endian — sum of bytes 3..63 |
| 3 | 1 | Command |
| 4 | 1 | Payload size |
| 5 | 2 | Offset, little endian |
| 7 | 1 | Status (`0x00` = success, `0xFF` = error, `0xFE` = end of transfer) |
| 8 | 56 | Payload |

### Commands

| Code | Name | Purpose |
|---|---|---|
| `0x01` | Begin | Start a configuration transaction |
| `0x02` | End | Commit the configuration |
| `0x03` | Read capabilities | Returns `AA 55 00 00 0D 7E 18` |
| `0x05` | Read config | Reads 34 bytes from offset 0 |
| `0x06` | Write config | Writes the 34-byte config block |
| `0x09` | Read colourset | Always returns zeros, not usable for readback |
| `0x0B` | Write colourset | Writes per-key RGB, 126 slots × 3 bytes |
| `0x1B` | Read key map | Returns the 126-byte key grid |

### Configuration block (34 bytes)

| Offset | Meaning |
|---|---|
| 0 | Profile |
| 1 | Effect mode |
| 2 | Brightness (0..5) |
| 3 | Speed (0..5) |
| 4 | Direction |
| 5 | Random colour flag |
| 6..8 | Effect colour RGB |
| 9 | Colour offset |
| 18 | LED mode |
| 25..26 | Active custom colourset |

Bytes 19..33 must be preserved when writing.

### Effect modes

| Value | Effect | Value | Effect |
|---|---|---|---|
| `0x01` | Corrugated | `0x0A` | Stars |
| `0x02` | Cloud | `0x0B` | Flowers |
| `0x03` | Serpentine | `0x0C` | Roll |
| `0x04` | Spectrum | `0x0D` | Wave Bar |
| `0x05` | Breath | `0x0E` | Cartoon |
| `0x06` | Normal | `0x0F` | Rain |
| `0x07` | Reaction | `0x10` | Scan |
| `0x08` | Ripples | `0x11` | Surmount |
| `0x09` | Traverse | `0x12` | Speed |
| | | `0x14` | Custom / Direct |

### Direct mode

1. Write the config with mode `0x14` inside a Begin/End transaction.
2. Write 378 bytes (126 slots × RGB) with command `0x0B`, also inside a
   Begin/End transaction.

### Timing note

The keyboard applies configuration writes asynchronously. A write becomes
visible in the device roughly half a second later, and writes are processed
in order with the last one winning. Read the config back if you need to
confirm that a change has landed.

The keyboard is a composite HID device: its vendor interface shares the
node with 3-byte live reports. When reading, skip any report that is not
64 bytes long and check that the command byte matches the request.

---

## Troubleshooting

**Device is not detected**

* Check `lsusb | grep -i 0c45` shows `0c45:8501`.
* Check `/dev/hidraw*` permissions — the vendor interface must be writable.
* Run `openrgb --list-devices` as the same user that will use OpenRGB.

**The lighting does not change**

* The keyboard queues writes; give it a second before checking.
* Confirm you are using the vendor node (report descriptor contains the
  `0xFF1C` usage page), not the boot keyboard interface.

**Keys are in the wrong place**

* Run `./pusat_rgb.py rowcolours` and compare against the key map above.

---

## Safety

The firmware updater in the vendor Windows application is **not** supported
and must not be run. This project only ever writes the lighting configuration
and the per-key colour buffer.
