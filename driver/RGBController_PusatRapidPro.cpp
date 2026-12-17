/*---------------------------------------------------------*\
| RGBController_PusatRapidPro.cpp                           |
|                                                           |
|   RGBController for Monster Pusat Rapid Pro keyboard      |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "RGBControllerKeyNames.h"
#include "RGBController_PusatRapidPro.h"

#define NA 0xFFFFFFFF

/*---------------------------------------------------------*\
| Physical LED layout, 6 rows x 19 columns.  Cell values    |
| are indices into the LED and buffer index arrays below.   |
|                                                           |
| The board uses a Turkish Q layout with an ISO Enter key,  |
| a dedicated "<" key next to the left shift and the        |
| Turkish letters ı, ğ, ü, ş, İ, ö and ç.                   |
\*---------------------------------------------------------*/
static const unsigned int pusat_rapid_pro_matrix[PUSAT_RAPID_PRO_MATRIX_HEIGHT][PUSAT_RAPID_PRO_MATRIX_WIDTH] =
{
    { 0x00, NA,   0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, NA,   0x0D, 0x0E, 0x0F, NA   },
    { 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, NA,   0x1E, 0x1F, 0x20, NA   },
    { 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, NA,   0x2E, 0x2F, 0x30, NA,   NA   },
    { 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, NA,   NA,   NA,   NA,   NA   },
    { 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, NA,   0x4D, NA,   NA,   NA   },
    { 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, NA,   NA,   NA,   NA,   NA,   NA,   NA,   0x56, 0x57, 0x58, NA   },
};

static const char *pusat_rapid_pro_leds[] =
{
    KEY_EN_ESCAPE,
    KEY_EN_F1,
    KEY_EN_F2,
    KEY_EN_F3,
    KEY_EN_F4,
    KEY_EN_F5,
    KEY_EN_F6,
    KEY_EN_F7,
    KEY_EN_F8,
    KEY_EN_F9,
    KEY_EN_F10,
    KEY_EN_F11,
    KEY_EN_F12,
    KEY_EN_PRINT_SCREEN,
    KEY_EN_SCROLL_LOCK,
    KEY_EN_PAUSE_BREAK,

    KEY_EN_BACK_TICK,
    KEY_EN_1,
    KEY_EN_2,
    KEY_EN_3,
    KEY_EN_4,
    KEY_EN_5,
    KEY_EN_6,
    KEY_EN_7,
    KEY_EN_8,
    KEY_EN_9,
    KEY_EN_0,
    KEY_EN_MINUS,
    KEY_EN_EQUALS,
    KEY_EN_BACKSPACE,
    KEY_EN_INSERT,
    KEY_EN_HOME,
    KEY_EN_PAGE_UP,

    KEY_EN_TAB,
    KEY_EN_Q,
    KEY_EN_W,
    KEY_EN_E,
    KEY_EN_R,
    KEY_EN_T,
    KEY_EN_Y,
    KEY_EN_U,
    KEY_TR_DOTLESS_I,
    KEY_EN_O,
    KEY_EN_P,
    KEY_TR_G_BREVE,
    KEY_TR_U_DIAERESIS,
    KEY_EN_DELETE,
    KEY_EN_END,
    KEY_EN_PAGE_DOWN,

    KEY_EN_CAPS_LOCK,
    KEY_EN_A,
    KEY_EN_S,
    KEY_EN_D,
    KEY_EN_F,
    KEY_EN_G,
    KEY_EN_H,
    KEY_EN_J,
    KEY_EN_K,
    KEY_EN_L,
    KEY_TR_S_CEDILLA,
    KEY_TR_I_DOTTED,
    KEY_EN_COMMA,
    KEY_EN_ISO_ENTER,

    KEY_EN_LEFT_SHIFT,
    KEY_TR_LESS_THAN,
    KEY_EN_Z,
    KEY_EN_X,
    KEY_EN_C,
    KEY_EN_V,
    KEY_EN_B,
    KEY_EN_N,
    KEY_EN_M,
    KEY_TR_O_DIAERESIS,
    KEY_TR_C_CEDILLA,
    KEY_EN_PERIOD,
    KEY_EN_FORWARD_SLASH,
    KEY_EN_RIGHT_SHIFT,
    KEY_EN_UP_ARROW,

    KEY_EN_LEFT_CONTROL,
    KEY_EN_LEFT_WINDOWS,
    KEY_EN_LEFT_ALT,
    KEY_EN_SPACE,
    KEY_EN_RIGHT_ALT,
    KEY_EN_RIGHT_FUNCTION,
    KEY_EN_MENU,
    KEY_EN_RIGHT_CONTROL,
    KEY_EN_LEFT_ARROW,
    KEY_EN_DOWN_ARROW,
    KEY_EN_RIGHT_ARROW,
};

/*---------------------------------------------------------*\
| Firmware colorset index for each LED in the order above.  |
| The firmware addresses the LEDs of a 21 column x 6 row     |
| logical grid, so a slot number is row * 21 + column.      |
| Slots without a physical LED are left untouched.          |
\*---------------------------------------------------------*/
static const unsigned char pusat_rapid_pro_led_map[] =
{
      0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  14,  15,  16,
     21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36,
     37,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  56,  57,
     58,  63,  64,  65,  66,  67,  68,  69,  70,  71,  72,  73,  74,  75,  76,  84,
     85,  86,  87,  88,  89,  90,  91,  92,  93,  94,  95,  96,  97,  99, 105, 106,
    107, 108, 109, 110, 111, 113, 119, 120, 121,
};

typedef struct
{
    const char* name;
    uint8_t     value;
} pusat_rapid_pro_mode_entry;

static const pusat_rapid_pro_mode_entry pusat_rapid_pro_modes[] =
{
    { "Corrugated", PUSAT_RAPID_PRO_MODE_WAVE       },
    { "Cloud",      PUSAT_RAPID_PRO_MODE_CLOUD      },
    { "Serpentine", PUSAT_RAPID_PRO_MODE_SERPENTINE },
    { "Spectrum",   PUSAT_RAPID_PRO_MODE_SPECTRUM   },
    { "Breath",     PUSAT_RAPID_PRO_MODE_BREATH     },
    { "Normal",     PUSAT_RAPID_PRO_MODE_NORMAL     },
    { "Reaction",   PUSAT_RAPID_PRO_MODE_REACTION   },
    { "Ripples",    PUSAT_RAPID_PRO_MODE_RIPPLES    },
    { "Traverse",   PUSAT_RAPID_PRO_MODE_TRAVERSE   },
    { "Stars",      PUSAT_RAPID_PRO_MODE_STARS      },
    { "Flowers",    PUSAT_RAPID_PRO_MODE_FLOWERS    },
    { "Roll",       PUSAT_RAPID_PRO_MODE_ROLL       },
    { "Wave Bar",   PUSAT_RAPID_PRO_MODE_WAVE_BAR   },
    { "Cartoon",    PUSAT_RAPID_PRO_MODE_CARTOON    },
    { "Rain",       PUSAT_RAPID_PRO_MODE_RAIN       },
    { "Scan",       PUSAT_RAPID_PRO_MODE_SCAN       },
    { "Surmount",   PUSAT_RAPID_PRO_MODE_SURMOUNT   },
    { "Speed",      PUSAT_RAPID_PRO_MODE_SPEED      },
};

RGBController_PusatRapidPro::RGBController_PusatRapidPro(PusatRapidProController* controller_ptr)
{
    controller  = controller_ptr;

    name        = controller->GetName();
    vendor      = "Monster";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "Monster Pusat Rapid Pro Keyboard";
    location    = controller->GetLocation();
    serial      = controller->GetSerial();

    SetupModes();
    SetupZones();
    LoadConfig();
}

RGBController_PusatRapidPro::~RGBController_PusatRapidPro()
{
    Shutdown();

    delete controller;
}

void RGBController_PusatRapidPro::SetupModes()
{
    mode Direct;
    Direct.name       = "Direct";
    Direct.value      = PUSAT_RAPID_PRO_MODE_DIRECT;
    Direct.flags      = MODE_FLAG_HAS_PER_LED_COLOR;
    Direct.color_mode = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    for(const pusat_rapid_pro_mode_entry& entry : pusat_rapid_pro_modes)
    {
        mode new_mode;
        new_mode.name           = entry.name;
        new_mode.value          = entry.value;
        new_mode.flags          = MODE_FLAG_HAS_SPEED
                                | MODE_FLAG_HAS_DIRECTION_LR
                                | MODE_FLAG_HAS_MODE_SPECIFIC_COLOR
                                | MODE_FLAG_HAS_RANDOM_COLOR
                                | MODE_FLAG_HAS_BRIGHTNESS
                                | MODE_FLAG_AUTOMATIC_SAVE;
        new_mode.speed_min      = PUSAT_RAPID_PRO_SPEED_FASTEST;
        new_mode.speed_max      = PUSAT_RAPID_PRO_SPEED_SLOWEST;
        new_mode.speed          = PUSAT_RAPID_PRO_SPEED_NORMAL;
        new_mode.brightness_min = PUSAT_RAPID_PRO_BRIGHTNESS_LOWEST;
        new_mode.brightness_max = PUSAT_RAPID_PRO_BRIGHTNESS_HIGHEST;
        new_mode.brightness     = PUSAT_RAPID_PRO_BRIGHTNESS_HIGHEST;
        new_mode.colors_min     = 1;
        new_mode.colors_max     = 1;
        new_mode.color_mode     = MODE_COLORS_RANDOM;
        new_mode.colors.resize(1);
        modes.push_back(new_mode);
    }
}

void RGBController_PusatRapidPro::SetupZones()
{
    zone keyboard_zone;
    keyboard_zone.name        = ZONE_EN_KEYBOARD;
    keyboard_zone.type        = ZONE_TYPE_MATRIX;
    keyboard_zone.leds_count  = sizeof(pusat_rapid_pro_leds) / sizeof(pusat_rapid_pro_leds[0]);
    keyboard_zone.leds_min    = keyboard_zone.leds_count;
    keyboard_zone.leds_max    = keyboard_zone.leds_count;
    keyboard_zone.matrix_map.Set(PUSAT_RAPID_PRO_MATRIX_HEIGHT, PUSAT_RAPID_PRO_MATRIX_WIDTH, (unsigned int *)pusat_rapid_pro_matrix);
    zones.push_back(keyboard_zone);

    leds.clear();
    colors.clear();

    for(unsigned int led_index = 0; led_index < keyboard_zone.leds_count; led_index++)
    {
        led new_led;
        new_led.name  = pusat_rapid_pro_leds[led_index];
        new_led.value = led_index;
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_PusatRapidPro::LoadConfig()
{
    PusatRapidProModeConfig config;

    if(controller->GetMode(config) < 0)
    {
        return;
    }

    uint8_t mode = config.mode;

    /*---------------------------------------------------------*\
    | The hardware custom mode is what the Direct mode uses     |
    \*---------------------------------------------------------*/
    if(mode == PUSAT_RAPID_PRO_MODE_CUSTOM)
    {
        mode = PUSAT_RAPID_PRO_MODE_DIRECT;
    }

    for(std::size_t mode_index = 0; mode_index < modes.size(); mode_index++)
    {
        if(config.random_colours)
        {
            if(modes[mode_index].flags & MODE_FLAG_HAS_RANDOM_COLOR)
            {
                modes[mode_index].color_mode = MODE_COLORS_RANDOM;
            }

            if(modes[mode_index].colors.size() > 0)
            {
                modes[mode_index].colors[0] = 0xFFFFFF;
            }
        }
        else
        {
            if(modes[mode_index].flags & MODE_FLAG_HAS_MODE_SPECIFIC_COLOR)
            {
                modes[mode_index].color_mode = MODE_COLORS_MODE_SPECIFIC;
            }

            if(modes[mode_index].colors.size() > 0)
            {
                modes[mode_index].colors[0] = config.colour;
            }
        }

        if(modes[mode_index].value == mode)
        {
            modes[mode_index].brightness = config.brightness;
            modes[mode_index].speed      = config.speed;

            if(modes[mode_index].flags & MODE_FLAG_HAS_DIRECTION_LR)
            {
                modes[mode_index].direction = (config.direction & 0x01) ? MODE_DIRECTION_RIGHT : MODE_DIRECTION_LEFT;
            }

            active_mode = mode_index;
        }
    }
}

void RGBController_PusatRapidPro::DeviceUpdateLEDs()
{
    if(modes[active_mode].value != PUSAT_RAPID_PRO_MODE_DIRECT)
    {
        return;
    }

    controller->SetLedsDirect(colors, pusat_rapid_pro_led_map);
}

void RGBController_PusatRapidPro::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_PusatRapidPro::DeviceUpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_PusatRapidPro::DeviceUpdateMode()
{
    PusatRapidProModeConfig config;

    config.mode           = modes[active_mode].value & 0xFF;
    config.brightness     = modes[active_mode].brightness;
    config.speed          = modes[active_mode].speed;
    config.direction      = (modes[active_mode].direction == MODE_DIRECTION_RIGHT) ? 0x01 : 0x00;
    config.random_colours = (modes[active_mode].color_mode == MODE_COLORS_RANDOM);
    config.colour         = 0;

    if(modes[active_mode].colors.size() > 0)
    {
        config.colour = modes[active_mode].colors[0];
    }

    if(modes[active_mode].value == PUSAT_RAPID_PRO_MODE_DIRECT)
    {
        config.mode           = PUSAT_RAPID_PRO_MODE_CUSTOM;
        config.brightness     = PUSAT_RAPID_PRO_BRIGHTNESS_HIGHEST;
        config.speed          = PUSAT_RAPID_PRO_SPEED_NORMAL;
        config.direction      = 0x00;
        config.random_colours = false;
        config.colour         = 0;
    }

    controller->SetMode(config);
}
