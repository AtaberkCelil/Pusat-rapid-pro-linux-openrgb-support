/*---------------------------------------------------------*\
| PusatRapidProController.cpp                               |
|                                                           |
|   Driver for Monster Pusat Rapid Pro keyboard             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <algorithm>
#include <cstring>
#include "LogManager.h"
#include "PusatRapidProController.h"
#include "StringUtils.h"

#define query_check_buffer(c) \
    do                        \
    {                         \
        if(!(c))              \
        {                     \
            return -256;      \
        }                     \
    } while(0)

PusatRapidProController::PusatRapidProController(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev                 = dev_handle;
    location            = path;
    name                = dev_name;
    map_size            = PUSAT_RAPID_PRO_KEY_COUNT;
    macros_size         = 0;

    /*---------------------------------------------------------*\
    | Get capabilities                                          |
    \*---------------------------------------------------------*/
    uint8_t buffer[7];
    if(Read(PUSAT_RAPID_PRO_CMD_READ_CAPABILITIES, 0, sizeof(buffer), buffer) < 0)
    {
        return;
    }

    if((buffer[0] != 0xAA) || (buffer[1] != 0x55))
    {
        return;
    }

    map_size    = buffer[5];
    macros_size = buffer[6] * 0x80;
}

PusatRapidProController::~PusatRapidProController()
{
    hid_close(dev);
}

std::string PusatRapidProController::GetName()
{
    return(name);
}

std::string PusatRapidProController::GetSerial()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

std::string PusatRapidProController::GetLocation()
{
    return("HID: " + location);
}

int PusatRapidProController::Query(uint8_t cmd, uint16_t offset, const uint8_t* idata, uint8_t size, uint8_t* odata)
{
    uint8_t buffer[PUSAT_RAPID_PRO_PACKET_SIZE];
    memset(buffer, 0, sizeof(buffer));

    buffer[0] = PUSAT_RAPID_PRO_REPORT_ID;
    buffer[3] = cmd;
    buffer[4] = size;
    buffer[5] = offset & 0xff;
    buffer[6] = (offset >> 8) & 0xff;

    if(idata)
    {
        memcpy(buffer + 8, idata, size);
    }

    uint16_t chksum = 0;
    for(uint8_t* p = &buffer[3]; p != &buffer[PUSAT_RAPID_PRO_PACKET_SIZE]; p++)
    {
        chksum += *p;
    }
    buffer[1] = chksum & 0xff;
    buffer[2] = (chksum >> 8) & 0xff;

    int bytes_read = 0;
    {
        const std::lock_guard<std::mutex> lock(query_mutex);

        hid_write(dev, buffer, sizeof(buffer));

        /*---------------------------------------------------------*\
        | The keyboard also emits unsolicited packets on the same    |
        | report ID, so keep reading until the answer for our own   |
        | command shows up.                                         |
        \*---------------------------------------------------------*/
        for(int attempt = 0; attempt < 10; attempt++)
        {
            bytes_read = hid_read_timeout(dev, buffer, sizeof(buffer), 1000);

            if(bytes_read <= 0)
            {
                break;
            }

            if((buffer[0] == PUSAT_RAPID_PRO_REPORT_ID) && (buffer[3] == cmd))
            {
                break;
            }
        }
    }

    query_check_buffer(bytes_read == sizeof(buffer));
    query_check_buffer(buffer[0] == PUSAT_RAPID_PRO_REPORT_ID);
    query_check_buffer(buffer[1] == (chksum & 0xff));
    query_check_buffer(buffer[2] == ((chksum >> 8) & 0xff));
    query_check_buffer(buffer[3] == cmd);
    query_check_buffer(buffer[5] == (offset & 0xff));
    query_check_buffer(buffer[6] == ((offset >> 8) & 0xff));

    if(buffer[7] != 0)
    {
        return -buffer[7];
    }

    size = buffer[4];
    if(size > PUSAT_RAPID_PRO_PACKET_SIZE - 8)
    {
        return -256;
    }

    if(odata)
    {
        memcpy(odata, buffer + 8, size);
    }

    return size;
}

int PusatRapidProController::BeginConfigure()
{
    return Query(PUSAT_RAPID_PRO_CMD_BEGIN_CONFIGURE);
}

int PusatRapidProController::EndConfigure()
{
    return Query(PUSAT_RAPID_PRO_CMD_END_CONFIGURE);
}

int PusatRapidProController::Read(uint8_t cmd, uint16_t offset, uint16_t size, uint8_t* odata)
{
    while(size > 0)
    {
        uint8_t pktsz = (uint8_t)std::min<size_t>(size, PUSAT_RAPID_PRO_PACKET_PAYLOAD_SIZE);
        int result = Query(cmd, offset, nullptr, pktsz, odata);

        if(result <= 0)
        {
            return result;
        }
        else if(result > size)
        {
            return -256;
        }

        offset += result;
        odata  += result;
        size   -= result;
    }

    return 0;
}

int PusatRapidProController::Write(uint8_t cmd, uint16_t offset, const uint8_t* idata, uint16_t size)
{
    while(size > 0)
    {
        uint8_t pktsz = (uint8_t)std::min<size_t>(size, PUSAT_RAPID_PRO_PACKET_PAYLOAD_SIZE);
        int result = Query(cmd, offset, idata, pktsz);

        if(result < 0)
        {
            return result;
        }

        offset += pktsz;
        idata  += pktsz;
        size   -= pktsz;
    }

    return 0;
}

int PusatRapidProController::GetMode(PusatRapidProModeConfig& config)
{
    uint8_t buffer[PUSAT_RAPID_PRO_CONFIG_SIZE];
    memset(buffer, 0, sizeof(buffer));

    int result = Read(PUSAT_RAPID_PRO_CMD_READ_CONFIG, PUSAT_RAPID_PRO_CONFIG_OFFSET, sizeof(buffer), buffer);

    if(result < 0)
    {
        return result;
    }

    config.mode           = buffer[PUSAT_RAPID_PRO_CONFIG_MODE];
    config.brightness     = buffer[PUSAT_RAPID_PRO_CONFIG_BRIGHTNESS];
    config.speed          = buffer[PUSAT_RAPID_PRO_CONFIG_SPEED];
    config.direction      = buffer[PUSAT_RAPID_PRO_CONFIG_DIRECTION];
    config.random_colours = buffer[PUSAT_RAPID_PRO_CONFIG_RANDOM_COLOR] != 0;
    config.colour         = ToRGBColor(buffer[PUSAT_RAPID_PRO_CONFIG_COLOR],
                                       buffer[PUSAT_RAPID_PRO_CONFIG_COLOR + 1],
                                       buffer[PUSAT_RAPID_PRO_CONFIG_COLOR + 2]);

    return 0;
}

void PusatRapidProController::SetMode(const PusatRapidProModeConfig& config)
{
    uint8_t buffer[PUSAT_RAPID_PRO_CONFIG_SIZE];
    memset(buffer, 0, sizeof(buffer));

    /*---------------------------------------------------------*\
    | Preserve the parts of the configuration we do not touch   |
    \*---------------------------------------------------------*/
    if(Read(PUSAT_RAPID_PRO_CMD_READ_CONFIG, PUSAT_RAPID_PRO_CONFIG_OFFSET, sizeof(buffer), buffer) < 0)
    {
        memset(buffer, 0, sizeof(buffer));
    }

    buffer[PUSAT_RAPID_PRO_CONFIG_MODE]                     = config.mode;
    buffer[PUSAT_RAPID_PRO_CONFIG_BRIGHTNESS]               = config.brightness;
    buffer[PUSAT_RAPID_PRO_CONFIG_SPEED]                    = config.speed;
    buffer[PUSAT_RAPID_PRO_CONFIG_DIRECTION]                = config.direction;
    buffer[PUSAT_RAPID_PRO_CONFIG_RANDOM_COLOR]             = config.random_colours ? 0xFF : 0x00;
    buffer[PUSAT_RAPID_PRO_CONFIG_COLOR]                    = RGBGetRValue(config.colour);
    buffer[PUSAT_RAPID_PRO_CONFIG_COLOR + 1]                = RGBGetGValue(config.colour);
    buffer[PUSAT_RAPID_PRO_CONFIG_COLOR + 2]                = RGBGetBValue(config.colour);
    buffer[PUSAT_RAPID_PRO_CONFIG_COLOR_OFFSET]             = 0x00;
    buffer[PUSAT_RAPID_PRO_CONFIG_LED_MODE]                 = 0x00;
    buffer[PUSAT_RAPID_PRO_CONFIG_CURRENT_CUSTOM_COLORSET]  = 0x00;

    BeginConfigure();
    Write(PUSAT_RAPID_PRO_CMD_WRITE_CONFIG, PUSAT_RAPID_PRO_CONFIG_OFFSET, buffer, sizeof(buffer));
    EndConfigure();
}

void PusatRapidProController::SetLedsDirect(const std::vector<RGBColor>& colours, const uint8_t* led_map)
{
    uint8_t buffer[PUSAT_RAPID_PRO_KEY_COUNT * 3];
    memset(buffer, 0, sizeof(buffer));

    size_t led_count = std::min(colours.size(), (size_t)126);

    for(size_t led = 0; led < led_count; led++)
    {
        unsigned int index = led_map[led] * 3;

        buffer[index]     = RGBGetRValue(colours[led]);
        buffer[index + 1] = RGBGetGValue(colours[led]);
        buffer[index + 2] = RGBGetBValue(colours[led]);
    }

    BeginConfigure();
    Write(PUSAT_RAPID_PRO_CMD_WRITE_CUSTOM_COLORS, 0, buffer, sizeof(buffer));
    EndConfigure();
}
