/*
 *
 *    Copyright (c) 2022 Project CHIP Authors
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


// DO NOT EDIT - Generated file
//
// Application configuration for Thermostat based on EMBER configuration
#pragma once

#include <app/util/cluster-config.h>
#include <clusters/Thermostat/AttributeIds.h>
#include <clusters/Thermostat/CommandIds.h>
#include <clusters/Thermostat/Enums.h>

#include <array>

namespace chip {
namespace app {
namespace Clusters {
namespace Thermostat {
namespace StaticApplicationConfig {
namespace detail {
inline constexpr AttributeId kEndpoint1EnabledAttributes[] = {
    Attributes::LocalTemperature::Id,
    Attributes::AbsMinHeatSetpointLimit::Id,
    Attributes::AbsMaxHeatSetpointLimit::Id,
    Attributes::AbsMinCoolSetpointLimit::Id,
    Attributes::AbsMaxCoolSetpointLimit::Id,
    Attributes::LocalTemperatureCalibration::Id,
    Attributes::OccupiedCoolingSetpoint::Id,
    Attributes::OccupiedHeatingSetpoint::Id,
    Attributes::MinHeatSetpointLimit::Id,
    Attributes::MaxHeatSetpointLimit::Id,
    Attributes::MinCoolSetpointLimit::Id,
    Attributes::MaxCoolSetpointLimit::Id,
    Attributes::MinSetpointDeadBand::Id,
    Attributes::ControlSequenceOfOperation::Id,
    Attributes::SystemMode::Id,
    Attributes::PresetTypes::Id,
    Attributes::NumberOfPresets::Id,
    Attributes::ActivePresetHandle::Id,
    Attributes::Presets::Id,
    Attributes::SetpointHoldExpiryTimestamp::Id,
    Attributes::GeneratedCommandList::Id,
    Attributes::AcceptedCommandList::Id,
    Attributes::AttributeList::Id,
    Attributes::FeatureMap::Id,
    Attributes::ClusterRevision::Id,
};
inline constexpr CommandId kEndpoint1EnabledCommands[] = {
    Commands::SetpointRaiseLower::Id,
    Commands::SetActivePresetRequest::Id,
    Commands::AtomicRequest::Id,
};
} // namespace detail

using FeatureBitmapType = Feature;

inline constexpr std::array<Clusters::StaticApplicationConfig::ClusterConfiguration<FeatureBitmapType>, 1 + 0> kFixedClusterConfig = { {
    {
        .endpointNumber = 1,
        .featureMap = BitFlags<FeatureBitmapType> {
            FeatureBitmapType::kHeating, // feature bit 0x1
            FeatureBitmapType::kCooling, // feature bit 0x2
            FeatureBitmapType::kAutoMode, // feature bit 0x20
            FeatureBitmapType::kPresets, // feature bit 0x100
        },
        .enabledAttributes =
            Span<const AttributeId>(detail::kEndpoint1EnabledAttributes),
        .enabledCommands =
            Span<const CommandId>(detail::kEndpoint1EnabledCommands),
    },
} };

// If a specific attribute is supported at all across all endpoint static instantiations
inline constexpr bool IsAttributeEnabledOnSomeEndpoint(AttributeId attributeId) {
  switch (attributeId) {
    case Attributes::LocalTemperature::Id:
      return true;
    case Attributes::AbsMinHeatSetpointLimit::Id:
      return true;
    case Attributes::AbsMaxHeatSetpointLimit::Id:
      return true;
    case Attributes::AbsMinCoolSetpointLimit::Id:
      return true;
    case Attributes::AbsMaxCoolSetpointLimit::Id:
      return true;
    case Attributes::LocalTemperatureCalibration::Id:
      return true;
    case Attributes::OccupiedCoolingSetpoint::Id:
      return true;
    case Attributes::OccupiedHeatingSetpoint::Id:
      return true;
    case Attributes::MinHeatSetpointLimit::Id:
      return true;
    case Attributes::MaxHeatSetpointLimit::Id:
      return true;
    case Attributes::MinCoolSetpointLimit::Id:
      return true;
    case Attributes::MaxCoolSetpointLimit::Id:
      return true;
    case Attributes::MinSetpointDeadBand::Id:
      return true;
    case Attributes::PresetTypes::Id:
      return true;
    case Attributes::NumberOfPresets::Id:
      return true;
    case Attributes::ActivePresetHandle::Id:
      return true;
    case Attributes::Presets::Id:
      return true;
    case Attributes::SetpointHoldExpiryTimestamp::Id:
      return true;
    case Attributes::GeneratedCommandList::Id:
      return true;
    case Attributes::AcceptedCommandList::Id:
      return true;
    case Attributes::AttributeList::Id:
      return true;
    case Attributes::FeatureMap::Id:
      return true;
    case Attributes::ClusterRevision::Id:
      return true;
    default:
      return false;
  }
}

// If a specific command is supported at all across all endpoint static instantiations
inline constexpr bool IsCommandEnabledOnSomeEndpoint(CommandId commandId) {
  switch (commandId) {
    case Commands::SetpointRaiseLower::Id:
      return true;
    case Commands::SetActivePresetRequest::Id:
      return true;
    case Commands::AtomicRequest::Id:
      return true;
    default:
      return false;
  }
}

} // namespace StaticApplicationConfig
} // namespace Thermostat
} // namespace Clusters
} // namespace app
} // namespace chip