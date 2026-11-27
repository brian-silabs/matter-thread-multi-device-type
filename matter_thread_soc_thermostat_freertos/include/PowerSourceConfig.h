/*
 * Copyright (c) Silicon Laboratories Inc.
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

namespace PowerSourceConfig {

// Load the persisted installation mode (or initialize a factory-new device to mains)
// and subscribe to Matter commissioning/factory-reset events.
bool Init();

bool IsBatteryPowered();
bool IsCommissionedModeLocked();
bool CliShouldBeEnabled();
void DisableCliIfCommissionedIcd();

// Configure the virtual source. A change is accepted only before commissioning and
// causes a software reboot so the Matter and Thread stacks start in the selected mode.
bool SetVirtualSource(bool batteryPowered);

} // namespace PowerSourceConfig
