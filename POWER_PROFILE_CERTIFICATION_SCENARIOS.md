# Matter over Thread power profiles and certification scenarios

## Purpose

This note separates Thread device behavior from Matter ICD behavior and
summarizes power/latency profiles and certification questions.

## Keep the terminology separate

Thread **FTD/MTD** describes the Thread device type and its capabilities. The
network role describes what it does after attaching:

- An FTD may be a Router or a non-routing end device. A router-eligible FTD
  may attach as a REED and be promoted to Router by the network. A router-
  ineligible FTD operates as a Full End Device (FED) and will not route.
- An MTD operates as a Minimal End Device (MED) with its receiver on, or as a
  Sleepy End Device (SED) with its receiver off between parent polls.

Matter **ICD** is a separate application-layer operating mode. Matter defines
ICD behavior independently of the underlying network and explicitly says that
Thread SED behavior and Matter ICD behavior should not be confused. A Thread
SED does not automatically make a Matter product an ICD, and an FTD/FED does
not inherently require Matter ICD behavior. If the product claims Matter ICD
support, it must meet the applicable ICD requirements in that profile.

References: [Thread Network Fundamentals](https://www.threadgroup.org/Portals/0/documents/support/Thread%20Network%20Fundamentals_v3.pdf),
[Matter 1.4 Core Specification](https://csa-iot.org/wp-content/uploads/2024/11/24-27349-006_Matter-1.4-Core-Specification.pdf).

## What a FED does with its network information

A FED and a MED both attach as children of a parent Router and keep their
receivers on while idle. A FED has an FTD stack and retains Router and address
information; a MED uses an MTD stack and relies more heavily on its parent.
This is a stack capability difference, not a second route for ordinary
outgoing unicast traffic.

For a FED, the retained information is used by the Thread stack to:

- track nearby Routers and link quality when evaluating a better parent;
- resolve IPv6 destinations and calculate path costs;
- establish links with neighboring Routers to receive forwarded multicast
  traffic, improving multicast reception; and
- expose Router, path-cost, and address-cache diagnostics to an application
  through OpenThread APIs, where enabled in the build.

The forwarding rule is explicit in [Thread 1.1.1, section 5.10.1.3](https://hacksterio.s3.amazonaws.com/uploads/attachments/774805/final_3669thread_1_1_1_specification_UcxB2FRIR4.pdf):
for a FED, the next hop for RLOC16 destinations is its parent. The
[current OpenThread Router-table implementation](https://github.com/openthread/openthread/blob/main/src/core/thread/router_table.cpp)
also selects the parent as a child's outgoing next hop. A FED does not forward
other devices' traffic or extend the mesh. It can receive multicast from
neighboring Routers; that does not make them alternate unicast next hops.

The Thread 1.4 specification text has not been checked directly for the exact
forwarding clause; access is through the [Thread Group specification request](https://threadgroup.org/ThreadSpec).
The parent forwarding statement above is supported by the 1.1.1 text and the
current OpenThread implementation, not presented here as a verified 1.4 quote.

For this single-FTD-image project, MED offers little distinct product value:
the smaller MTD implementation is not recovered by selecting a runtime link
mode in an FTD binary. FED is the always-listening, non-routing FTD choice;
SED is the profile that reduces idle radio power.

## Profile options

| Scenario | Thread behavior | Matter behavior | Latency and power tradeoff |
|---|---|---|---|
| **Mains mesh extender** | FTD, router eligible. It may join as a REED and become a Router when the network needs it. | Ordinary Matter device; ICD is not required by this Thread role. | Always listening and can route once promoted. Appropriate when the product should extend the mesh. |
| **Mains low-latency end device** | FTD in the FED role: router-ineligible, with Rx-on-when-idle enabled. It remains an end device and does not extend the mesh. | Ordinary Matter behavior; ICD is not required. | Continuously listening gives low Thread downlink latency, with higher radio power than a sleepy profile. |
| **Battery, responsive** | SED behavior: Rx-off-when-idle and periodic parent polling. | Matter ICD SIT, with slow polling configured within the SIT limit. | Lower power than an always-listening device; idle downlink latency is bounded by the slow-poll interval. |
| **Battery, extended sleep** | SED behavior with longer idle periods. | Matter ICD LIT, with the required LIT/Check-In Protocol (CIP) and User Active Mode Trigger (UAT) support. | Better sleep potential with longer periods of unavailability and more dependence on check-in/active-mode exchanges. |

The FED option is not an “FTD-SED.” SED is the Thread sleepy role; FED is a
non-routing FTD role. An FTD-capable image may be configured to use the
SleepyEndDevice link mode, but certification and product descriptions should
use the operational Thread profile and the supported stack capabilities, not
the library name alone.

## Single-firmware feasibility

A single image can in principle contain the needed Thread and Matter features
and select a profile before Thread starts and before commissioning. The
persisted installation choice can lock after commissioning, as this PoC
already does for mains versus battery.

That does not make all profiles available automatically. The image must build
the features required by each selected profile. Matter’s generated ZAP data
model is also fixed at build time: clusters cannot simply be added or removed
when the power profile changes. If Matter ICD is optional across profiles, the
cluster set, ICD manager startup, and advertised ICD support must be made
consistent with the selected product behavior.

## Certification implications

Certification feasibility depends on the exact stack version, library,
declared product behavior, and certification path confirmed with Silicon Labs
and Thread Group.

- **Thread:** declare and validate each claimed behavior. Router/REED, FED, and
  SED/MTD are distinct operational profiles. A product supporting more than one
  profile should expect the applicable tests for each claimed role/configuration.
  Certification by inheritance may be available for eligible certified
  components and product families; it is not automatic for a customized,
  multi-profile application.
- **Matter:** Thread role does not itself require Matter ICD. If ICD support is
  exposed, Matter ICD requirements and tests apply. The ordinary Matter FED
  profile can operate without ICD, but the firmware must not advertise or
  expose ICD behavior inconsistently with its actual implementation.
- **One product vs. multiple candidates:** Thread Group and the test lab should
  confirm whether the modes can be covered under one product certification
  candidate or require separate treatment. The answer can depend on how the
  modes are selected, whether the production product exposes them, and the
  certified library/inheritance conditions.

Thread Group describes product certification through Authorized Test Lab
testing or eligible inheritance in its [certification process](https://threadgroup.org/What-is-Thread/Certification).

## Current project status

- The build includes `OPENTHREAD_FTD=1` and the Matter ICD server.
- Startup currently selects Thread Router for mains and Thread
  SleepyEndDevice for battery. There is no FED selection in the startup logic
  yet.
- The current ICD config uses a 15-second transport idle interval, consistent
  with the project’s SIT setup. `CHIP_CONFIG_ENABLE_ICD_LIT`,
  `CHIP_CONFIG_ENABLE_ICD_CIP`, and `CHIP_CONFIG_ENABLE_ICD_UAT` are all `0`;
  therefore LIT is not currently enabled.
- The Matter SDK initializes ICD support for the build, and the ZAP model is
  static. The current application does not have a runtime switch that makes
  the mains profile a fully non-ICD Matter configuration.

Relevant project files:

- `matter_thread_soc_thermostat_freertos/matter_2.9.2/third_party/matter_sdk/examples/platform/silabs/MatterConfig.cpp`
- `matter_thread_soc_thermostat_freertos/config/sl_matter_icd_config.h`
- `matter_thread_soc_thermostat_freertos/config/app/icd/server/ICDServerBuildConfig.h`
- `matter_thread_soc_thermostat_freertos/cmake_gcc/matter_thread_soc_thermostat_freertos.cmake`
- `matter_thread_soc_thermostat_freertos/autogen/zap-generated/`

## Certification and configuration items to resolve

1. Does the selected Silicon Labs OpenThread library/version support and
   qualify for certification/inheritance in both the Router/REED and FED
   behaviors used by this product?
2. Can the same production image be submitted as a multi-role Thread product,
   or should the mains and battery configurations be separate certification
   candidates?
3. For the FED profile, should Matter ICD support be absent, or should the
   product retain ICD support even though the Thread receiver remains on?
   Confirm the required ZAP data model, ICD manager behavior, and advertised
   features for the chosen answer.
4. Select SIT only or include LIT. LIT requires enabling and validating the
   currently disabled LIT/CIP/UAT features.

## Profile summary

The candidate behaviors are **mains routing FTD**, **mains always-listening
FED without Matter ICD**, and **battery SED with Matter ICD SIT or LIT**. A
single image can support these in principle. The current project implements
mains Router and battery SIT/SED; the other profiles require further work.
Certification scope depends on Silicon Labs and Thread Group confirmation and
testing of every claimed profile.
