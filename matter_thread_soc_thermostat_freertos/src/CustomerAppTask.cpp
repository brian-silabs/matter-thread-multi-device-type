/*
 *
 *    Copyright (c) 2020 Project CHIP Authors
 *    Copyright (c) 2019 Google LLC.
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

/**
 * @file
 * @brief Customer-facing AppTask definition site.
 *
 * Add `*Impl()` overrides here to customize individual AppTask behaviors.
 * Any `*Impl()` you do not override keeps the default AppTask behavior.
 *
 * See the app README ("Override API Reference") for the full list of
 * overridable methods.
 */

#include "CustomerAppTask.h"
#include "PowerSourceConfig.h"

#include <sl_component_catalog.h>

#include <cstring>
#include <lib/support/CodeUtils.h>

#if defined(ENABLE_CHIP_SHELL)
#include <lib/shell/Engine.h>
#include <lib/shell/streamer.h>

namespace {

using chip::Shell::Engine;
using chip::Shell::shell_command_t;
using chip::Shell::streamer_get;
using chip::Shell::streamer_printf;

CHIP_ERROR PowerSourceCommand(int argc, char ** argv)
{
    if (argc == 0)
    {
        streamer_printf(streamer_get(), "Power source: %s (%s)\r\n",
                        PowerSourceConfig::IsBatteryPowered() ? "battery" : "mains",
                        PowerSourceConfig::IsCommissionedModeLocked() ? "locked after commissioning" : "factory new");
        return CHIP_NO_ERROR;
    }

    if (argc != 1 || (strcmp(argv[0], "mains") != 0 && strcmp(argv[0], "battery") != 0))
    {
        streamer_printf(streamer_get(), "Usage: power-source [mains|battery]\r\n");
        return CHIP_ERROR_INVALID_ARGUMENT;
    }

    const bool batteryPowered = strcmp(argv[0], "battery") == 0;
    if (PowerSourceConfig::IsCommissionedModeLocked())
    {
        if (batteryPowered == PowerSourceConfig::IsBatteryPowered())
        {
            streamer_printf(streamer_get(), "Power source already locked to %s after commissioning.\r\n",
                            batteryPowered ? "battery" : "mains");
            return CHIP_NO_ERROR;
        }

        streamer_printf(streamer_get(),
                        "ERROR: power source does not match commissioned device mode (%s); no settings changed. "
                        "Factory reset Matter to select a new source.\r\n",
                        PowerSourceConfig::IsBatteryPowered() ? "battery" : "mains");
        return CHIP_ERROR_INCORRECT_STATE;
    }

    if (!PowerSourceConfig::SetVirtualSource(batteryPowered))
    {
        streamer_printf(streamer_get(), "ERROR: failed to save power source in NVM3; no reboot requested.\r\n");
        return CHIP_ERROR_INTERNAL;
    }

    streamer_printf(streamer_get(), "Power source set to %s. Rebooting to start the matching Matter/Thread mode.\r\n",
                    batteryPowered ? "battery" : "mains");
    return CHIP_NO_ERROR;
}

const shell_command_t kPowerSourceCommand = { &PowerSourceCommand, "power-source",
                                               "Get/set virtual supply mode: power-source [mains|battery]" };

} // namespace
#endif // ENABLE_CHIP_SHELL

CustomerAppTask CustomerAppTask::sAppTask;

AppTask & AppTask::GetAppTask()
{
    return CustomerAppTask::GetAppTask();
}

CHIP_ERROR CustomerAppTask::AppInitImpl()
{
    CHIP_ERROR err = AppTask::AppInit();
    ReturnErrorOnFailure(err);

#if defined(ENABLE_CHIP_SHELL)
    Engine::Root().RegisterCommands(&kPowerSourceCommand, 1);
#endif

    return CHIP_NO_ERROR;
}
