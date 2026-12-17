/*---------------------------------------------------------*\
| RGBController_PusatRapidPro.h                             |
|                                                           |
|   RGBController for Monster Pusat Rapid Pro keyboard      |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "PusatRapidProController.h"

class RGBController_PusatRapidPro : public RGBController
{
public:
    RGBController_PusatRapidPro(PusatRapidProController* controller_ptr);
    ~RGBController_PusatRapidPro();

    void SetupZones();

    void DeviceUpdateLEDs();
    void DeviceUpdateZoneLEDs(int zone);
    void DeviceUpdateSingleLED(int led);

    void DeviceUpdateMode();

private:
    void SetupModes();
    void LoadConfig();

    PusatRapidProController* controller;
};
