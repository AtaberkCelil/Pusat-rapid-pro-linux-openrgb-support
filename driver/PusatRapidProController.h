/*---------------------------------------------------------*\
| PusatRapidProController.h                                 |
|                                                           |
|   Driver for Monster Pusat Rapid Pro keyboard             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <mutex>
#include <string>
#include <hidapi.h>
#include "RGBController.h"

#define PUSAT_RAPID_PRO_PACKET_SIZE                 64
#define PUSAT_RAPID_PRO_REPORT_ID                   0x04
#define PUSAT_RAPID_PRO_PACKET_PAYLOAD_SIZE         56

#define PUSAT_RAPID_PRO_MATRIX_HEIGHT               6
#define PUSAT_RAPID_PRO_MATRIX_WIDTH                19

#define PUSAT_RAPID_PRO_KEY_COUNT                   0x7e
#define PUSAT_RAPID_PRO_COLORSET_SIZE               0x200
#define PUSAT_RAPID_PRO_CUSTOM_COLORSET_COUNT       32

#define PUSAT_RAPID_PRO_CONFIG_OFFSET               0x00
#define PUSAT_RAPID_PRO_CONFIG_SIZE                 34

enum
{
    PUSAT_RAPID_PRO_CMD_BEGIN_CONFIGURE             = 0x01,
    PUSAT_RAPID_PRO_CMD_END_CONFIGURE               = 0x02,
    PUSAT_RAPID_PRO_CMD_READ_CAPABILITIES           = 0x03,
    PUSAT_RAPID_PRO_CMD_READ_CONFIG                 = 0x05,
    PUSAT_RAPID_PRO_CMD_WRITE_CONFIG                = 0x06,
    PUSAT_RAPID_PRO_CMD_READ_LIVE_FRAME             = 0x07,
    PUSAT_RAPID_PRO_CMD_READ_CUSTOM_COLORS          = 0x09,
    PUSAT_RAPID_PRO_CMD_WRITE_CUSTOM_COLORS         = 0x0B,
    PUSAT_RAPID_PRO_CMD_READ_KEY_MAP                = 0x1B,
};

enum
{
    PUSAT_RAPID_PRO_CONFIG_MODE                     = 0x01,
    PUSAT_RAPID_PRO_CONFIG_BRIGHTNESS               = 0x02,
    PUSAT_RAPID_PRO_CONFIG_SPEED                    = 0x03,
    PUSAT_RAPID_PRO_CONFIG_DIRECTION                = 0x04,
    PUSAT_RAPID_PRO_CONFIG_RANDOM_COLOR             = 0x05,
    PUSAT_RAPID_PRO_CONFIG_COLOR                    = 0x06,
    PUSAT_RAPID_PRO_CONFIG_COLOR_OFFSET             = 0x09,
    PUSAT_RAPID_PRO_CONFIG_LED_MODE                 = 0x12,
    PUSAT_RAPID_PRO_CONFIG_CURRENT_CUSTOM_COLORSET  = 0x1A,
};

enum
{
    PUSAT_RAPID_PRO_MODE_WAVE                       = 0x01, /* Corrugated       */
    PUSAT_RAPID_PRO_MODE_CLOUD                      = 0x02, /* Cloud            */
    PUSAT_RAPID_PRO_MODE_SERPENTINE                 = 0x03, /* Serpentine       */
    PUSAT_RAPID_PRO_MODE_SPECTRUM                   = 0x04, /* Spectrum         */
    PUSAT_RAPID_PRO_MODE_BREATH                     = 0x05, /* Breath           */
    PUSAT_RAPID_PRO_MODE_NORMAL                     = 0x06, /* Normal           */
    PUSAT_RAPID_PRO_MODE_REACTION                   = 0x07, /* Reaction         */
    PUSAT_RAPID_PRO_MODE_RIPPLES                    = 0x08, /* Ripples          */
    PUSAT_RAPID_PRO_MODE_TRAVERSE                   = 0x09, /* Traverse         */
    PUSAT_RAPID_PRO_MODE_STARS                      = 0x0A, /* Stars            */
    PUSAT_RAPID_PRO_MODE_FLOWERS                    = 0x0B, /* Flowers          */
    PUSAT_RAPID_PRO_MODE_ROLL                       = 0x0C, /* Roll             */
    PUSAT_RAPID_PRO_MODE_WAVE_BAR                   = 0x0D, /* Wave             */
    PUSAT_RAPID_PRO_MODE_CARTOON                    = 0x0E, /* Cartoon          */
    PUSAT_RAPID_PRO_MODE_RAIN                       = 0x0F, /* Rain             */
    PUSAT_RAPID_PRO_MODE_SCAN                       = 0x10, /* Scan             */
    PUSAT_RAPID_PRO_MODE_SURMOUNT                   = 0x11, /* Surmount         */
    PUSAT_RAPID_PRO_MODE_SPEED                      = 0x12, /* Speed            */
    PUSAT_RAPID_PRO_MODE_CUSTOM                     = 0x14, /* Custom colors    */

    PUSAT_RAPID_PRO_MODE_DIRECT                     = 0xFF, /* Software mode    */
};

enum
{
    PUSAT_RAPID_PRO_BRIGHTNESS_LOWEST               = 0x00,
    PUSAT_RAPID_PRO_BRIGHTNESS_HIGHEST              = 0x05,
};

enum
{
    PUSAT_RAPID_PRO_SPEED_FASTEST                   = 0x00,
    PUSAT_RAPID_PRO_SPEED_NORMAL                    = 0x03,
    PUSAT_RAPID_PRO_SPEED_SLOWEST                   = 0x05,
};

struct PusatRapidProModeConfig
{
    uint8_t  mode;
    uint8_t  brightness;
    uint8_t  speed;
    uint8_t  direction;
    bool     random_colours;
    RGBColor colour;
};

class PusatRapidProController
{
public:
    PusatRapidProController(hid_device* dev_handle, const char* path, std::string dev_name);
    ~PusatRapidProController();

    std::string GetName();
    std::string GetSerial();
    std::string GetLocation();

    int  Query(uint8_t cmd, uint16_t offset = 0, const uint8_t* idata = nullptr, uint8_t size = 0, uint8_t* odata = nullptr);
    int  BeginConfigure();
    int  EndConfigure();
    int  Read(uint8_t cmd, uint16_t offset, uint16_t size, uint8_t* odata);
    int  Write(uint8_t cmd, uint16_t offset, const uint8_t* idata, uint16_t size);

    int  GetMode(PusatRapidProModeConfig& config);
    void SetMode(const PusatRapidProModeConfig& config);
    void SetLedsDirect(const std::vector<RGBColor>& colours, const uint8_t* led_map);

private:
    std::string name;
    std::string location;
    hid_device* dev;

    size_t      map_size;
    size_t      macros_size;

    std::mutex  query_mutex;
};
