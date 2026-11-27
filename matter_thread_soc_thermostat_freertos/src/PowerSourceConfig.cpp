/*
 * Copyright (c) Silicon Laboratories Inc.
 * SPDX-License-Identifier: Apache-2.0
 */

#include "PowerSourceConfig.h"

#include <nvm3_default.h>
#include <app/server/Server.h>
#include <platform/CHIPDeviceEvent.h>
#include <platform/PlatformManager.h>
#include <platform/silabs/platformAbstraction/SilabsPlatform.h>
#include <uart.h>
#include <sl_status.h>

#include <cstring>

namespace PowerSourceConfig {
namespace {

// Application-reserved NVM3 key. Keep this key outside SDK/PSA allocated ranges.
constexpr nvm3_ObjectKey_t kPowerSourceKey = 0x07FF00;
constexpr uint32_t kRecordMagic            = 0x50575231; // "PWR1"
constexpr uint8_t kRecordVersion           = 1;
constexpr uint8_t kMainsPowered            = 0;
constexpr uint8_t kBatteryPowered           = 1;

struct PowerSourceRecord
{
    uint32_t magic;
    uint8_t version;
    uint8_t source;
    uint8_t commissioned;
    uint8_t reserved;
};

PowerSourceRecord sRecord{};
bool sInitialized = false;

bool WriteRecord()
{
    return nvm3_writeData(nvm3_defaultHandle, kPowerSourceKey, &sRecord, sizeof(sRecord)) == SL_STATUS_OK;
}

void OnMatterEvent(const chip::DeviceLayer::ChipDeviceEvent * event, intptr_t)
{
    if (event == nullptr)
    {
        return;
    }

    switch (event->Type)
    {
    case chip::DeviceLayer::DeviceEventType::kCommissioningComplete:
    case chip::DeviceLayer::DeviceEventType::kServerReady:
        // kServerReady also repairs a missing lock record after an interrupted
        // commissioning-complete write or an upgrade from an older application.
        if (event->Type == chip::DeviceLayer::DeviceEventType::kServerReady &&
            chip::Server::GetInstance().GetFabricTable().FabricCount() == 0)
        {
            break;
        }
        if (sInitialized && !sRecord.commissioned)
        {
            sRecord.commissioned = 1;
            if (!WriteRecord())
            {
                // Do not pretend the selected power source has been locked if NVM3 failed.
                sRecord.commissioned = 0;
            }
        }
        DisableCliIfCommissionedIcd();
        break;

    case chip::DeviceLayer::DeviceEventType::kFactoryReset:
        // Matter posts this event before it erases fabrics and reboots. The custom key
        // is removed here; no other fabric-removal or provisioning event clears it.
        if (sInitialized && nvm3_deleteObject(nvm3_defaultHandle, kPowerSourceKey) == SL_STATUS_OK)
        {
            sRecord = {};
            sInitialized = false;
        }
        break;

    default:
        break;
    }
}

} // namespace

bool Init()
{
    if (nvm3_defaultHandle == nullptr)
    {
        return false;
    }

    const sl_status_t readStatus = nvm3_readData(nvm3_defaultHandle, kPowerSourceKey, &sRecord, sizeof(sRecord));
    if (readStatus == SL_STATUS_NOT_FOUND)
    {
        // Factory-new devices always start as mains powered unless changed by CLI.
        sRecord = { kRecordMagic, kRecordVersion, kMainsPowered, 0, 0 };
        if (!WriteRecord())
        {
            return false;
        }
    }
    else if (readStatus != SL_STATUS_OK || sRecord.magic != kRecordMagic || sRecord.version != kRecordVersion ||
             sRecord.source > kBatteryPowered || sRecord.commissioned > 1)
    {
        // Fail closed on damaged or incompatible state; silently defaulting could
        // change a commissioned device's Thread role.
        return false;
    }

    sInitialized = true;
    return chip::DeviceLayer::PlatformMgr().AddEventHandler(OnMatterEvent) == CHIP_NO_ERROR;
}

bool IsBatteryPowered()
{
    return sInitialized && sRecord.source == kBatteryPowered;
}

bool IsCommissionedModeLocked()
{
    return sInitialized && sRecord.commissioned != 0;
}

bool CliShouldBeEnabled()
{
    return !(sInitialized && sRecord.commissioned && sRecord.source == kBatteryPowered);
}

void DisableCliIfCommissionedIcd()
{
    if (!CliShouldBeEnabled())
    {
        uartConsoleDisableRx();
    }
}

bool SetVirtualSource(bool batteryPowered)
{
    if (!sInitialized || sRecord.commissioned)
    {
        return false;
    }

    const uint8_t selectedSource = batteryPowered ? kBatteryPowered : kMainsPowered;
    if (sRecord.source == selectedSource)
    {
        return true;
    }

    const uint8_t previousSource = sRecord.source;
    sRecord.source = selectedSource;
    if (!WriteRecord())
    {
        sRecord.source = previousSource;
        return false;
    }

    chip::DeviceLayer::Silabs::GetPlatform().SoftwareReset();
    return true;
}

} // namespace PowerSourceConfig
