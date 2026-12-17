/*---------------------------------------------------------*\
| PusatRapidProControllerDetect.cpp                         |
|                                                           |
|   Detector for Monster Pusat Rapid Pro keyboard           |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "PusatRapidProController.h"
#include "RGBController_PusatRapidPro.h"

#define PUSAT_RAPID_PRO_VID                         0x0C45
#define PUSAT_RAPID_PRO_PID                         0x8501
#define PUSAT_RAPID_PRO_KEYBOARD_USAGE_PAGE         0xFF1C
#define PUSAT_RAPID_PRO_KEYBOARD_USAGE              0x0092

DetectedControllers DetectPusatRapidProControllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev = hid_open_path(info->path);

    if(dev)
    {
        PusatRapidProController*     controller     = new PusatRapidProController(dev, info->path, name);
        RGBController_PusatRapidPro* rgb_controller = new RGBController_PusatRapidPro(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IPU("Monster Pusat Rapid Pro", DetectPusatRapidProControllers, PUSAT_RAPID_PRO_VID, PUSAT_RAPID_PRO_PID, 1, PUSAT_RAPID_PRO_KEYBOARD_USAGE_PAGE, PUSAT_RAPID_PRO_KEYBOARD_USAGE);
