#!/usr/bin/env python3
"""
Monster Pusat Rapid Pro - Turkish Q TKL physical layout generator.

The firmware addresses LEDs by a flat slot number.  The key map table
returned by command 0x1B is the transpose of a 21 column x 6 row logical
grid, i.e. slot = row * 21 + column.  Only the slots listed in the rows
below have a physical LED on this TKL board; every other slot is either a
hole in the grid or belongs to an unused numeric keypad.

Every entry below was confirmed by lighting individual firmware slots and
reading the keycap legends off the board.
"""

GRID_W = 21
GRID_H = 6

# ------------------------------------------------------------ the keys ----
# (slot, OpenRGB key name, matrix column)
ROW0 = [
    (0,  "KEY_EN_ESCAPE",         0),
    (1,  "KEY_EN_F1",             2),
    (2,  "KEY_EN_F2",             3),
    (3,  "KEY_EN_F3",             4),
    (4,  "KEY_EN_F4",             5),
    (5,  "KEY_EN_F5",             6),
    (6,  "KEY_EN_F6",             7),
    (7,  "KEY_EN_F7",             8),
    (8,  "KEY_EN_F8",             9),
    (9,  "KEY_EN_F9",            10),
    (10, "KEY_EN_F10",           11),
    (11, "KEY_EN_F11",           12),
    (12, "KEY_EN_F12",           13),
    (14, "KEY_EN_PRINT_SCREEN",  15),
    (15, "KEY_EN_SCROLL_LOCK",   16),
    (16, "KEY_EN_PAUSE_BREAK",   17),
]

ROW1 = [
    (21, "KEY_EN_BACK_TICK",      0),
    (22, "KEY_EN_1",              1),
    (23, "KEY_EN_2",              2),
    (24, "KEY_EN_3",              3),
    (25, "KEY_EN_4",              4),
    (26, "KEY_EN_5",              5),
    (27, "KEY_EN_6",              6),
    (28, "KEY_EN_7",              7),
    (29, "KEY_EN_8",              8),
    (30, "KEY_EN_9",              9),
    (31, "KEY_EN_0",             10),
    (32, "KEY_EN_MINUS",         11),
    (33, "KEY_EN_EQUALS",        12),
    (34, "KEY_EN_BACKSPACE",     13),
    (35, "KEY_EN_INSERT",        15),
    (36, "KEY_EN_HOME",          16),
    (37, "KEY_EN_PAGE_UP",       17),
]

ROW2 = [
    (42, "KEY_EN_TAB",             0),
    (43, "KEY_EN_Q",               1),
    (44, "KEY_EN_W",               2),
    (45, "KEY_EN_E",               3),
    (46, "KEY_EN_R",               4),
    (47, "KEY_EN_T",               5),
    (48, "KEY_EN_Y",               6),
    (49, "KEY_EN_U",               7),
    (50, "KEY_TR_DOTLESS_I",       8),
    (51, "KEY_EN_O",               9),
    (52, "KEY_EN_P",              10),
    (53, "KEY_TR_G_BREVE",        11),
    (54, "KEY_TR_U_DIAERESIS",    12),
    (56, "KEY_EN_DELETE",         14),
    (57, "KEY_EN_END",            15),
    (58, "KEY_EN_PAGE_DOWN",      16),
]

ROW3 = [
    (63, "KEY_EN_CAPS_LOCK",       0),
    (64, "KEY_EN_A",               1),
    (65, "KEY_EN_S",               2),
    (66, "KEY_EN_D",               3),
    (67, "KEY_EN_F",               4),
    (68, "KEY_EN_G",               5),
    (69, "KEY_EN_H",               6),
    (70, "KEY_EN_J",               7),
    (71, "KEY_EN_K",               8),
    (72, "KEY_EN_L",               9),
    (73, "KEY_TR_S_CEDILLA",      10),
    (74, "KEY_TR_I_DOTTED",       11),
    (75, "KEY_EN_COMMA",          12),
    (76, "KEY_EN_ISO_ENTER",      13),
]

ROW4 = [
    (84, "KEY_EN_LEFT_SHIFT",      0),
    (85, "KEY_TR_LESS_THAN",       1),
    (86, "KEY_EN_Z",               2),
    (87, "KEY_EN_X",               3),
    (88, "KEY_EN_C",               4),
    (89, "KEY_EN_V",               5),
    (90, "KEY_EN_B",               6),
    (91, "KEY_EN_N",               7),
    (92, "KEY_EN_M",               8),
    (93, "KEY_TR_O_DIAERESIS",     9),
    (94, "KEY_TR_C_CEDILLA",      10),
    (95, "KEY_EN_PERIOD",         11),
    (96, "KEY_EN_FORWARD_SLASH",  12),
    (97, "KEY_EN_RIGHT_SHIFT",    13),
    (99, "KEY_EN_UP_ARROW",       15),
]

ROW5 = [
    (105, "KEY_EN_LEFT_CONTROL",    0),
    (106, "KEY_EN_LEFT_WINDOWS",    1),
    (107, "KEY_EN_LEFT_ALT",        2),
    (108, "KEY_EN_SPACE",           3),
    (109, "KEY_EN_RIGHT_ALT",       4),
    (110, "KEY_EN_RIGHT_FUNCTION",  5),
    (111, "KEY_EN_MENU",            6),
    (113, "KEY_EN_RIGHT_CONTROL",   7),
    (119, "KEY_EN_LEFT_ARROW",     15),
    (120, "KEY_EN_DOWN_ARROW",     16),
    (121, "KEY_EN_RIGHT_ARROW",    17),
]

ROWS = [ROW0, ROW1, ROW2, ROW3, ROW4, ROW5]

LED_NAMES = [name for row in ROWS for (_s, name, _c) in row]
LED_SLOTS = [slot for row in ROWS for (slot, _n, _c) in row]

# Every firmware slot that carries a physical LED.
LIVE = set(LED_SLOTS)

MATRIX_W = 19


def matrix():
    """Build the OpenRGB matrix map (6 x 19)."""
    grid = [[None] * MATRIX_W for _ in range(GRID_H)]

    for row_index, row in enumerate(ROWS):
        for slot, _name, col in row:
            grid[row_index][col] = LED_SLOTS.index(slot)

    return grid


def firmware_grid():
    """Rebuild the 21 x 6 firmware grid with the slot numbers."""
    out = []
    for row_index in range(GRID_H):
        out.append([LED_SLOTS.index(LED_SLOTS[r * GRID_W + c]) if False else None
                    for c in range(GRID_W)])
    return out


def cpp_matrix():
    grid = matrix()
    lines = []
    for row in grid:
        cells = []
        for v in row:
            cells.append("NA" if v is None else "0x%02X" % v)
        lines.append("    { " + ", ".join(cells) + " },")
    return "\n".join(lines)


def cpp_names():
    return "\n".join("    %s," % n for n in LED_NAMES)


def cpp_slots():
    out = []
    for i in range(0, len(LED_SLOTS), 16):
        chunk = LED_SLOTS[i:i + 16]
        out.append("    " + ", ".join("%3d" % s for s in chunk) + ",")
    return "\n".join(out)


if __name__ == "__main__":
    print("live keys:", len(LED_NAMES))
    print()
    print(cpp_matrix())
    print()
    print(cpp_slots())
