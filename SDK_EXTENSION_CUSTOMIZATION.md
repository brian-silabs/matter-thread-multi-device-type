# Customizing the Silicon Labs Matter SLC extension

## Scope

This project references the Silicon Labs Matter extension version `2.9.2` in
`matter_thread_soc_thermostat_freertos/matter_thread_soc_thermostat_freertos.slcp`.
The installed package is separate from this repository; the customized
extension source is not checked in here. This guide describes how to maintain
a version-controlled local fork and the SLC change needed for an FTD build
with Matter ICD support.

Locate the installed package with Simplicity Installer / SLT (`slt locate
matter_extension --json`). Treat that package location as a read-only reference.
Do not edit the package cache: updates can replace it, and the resulting
changes would not be reproducible on another workstation.

## Fork and select the extension

1. Copy or fork the complete `matter_extension` source tree into a
   version-controlled working directory. Keep the extension's directory
   structure intact, including `matter.slce` and `slc/component/`.
2. Initialize Git in the fork and commit the unmodified source as a baseline.
3. In `matter.slce`, give the extension a recognizable description/label for
   Studio. If installing it side by side with the official package, assign a
   distinct extension version/identity and update the project's
   `sdk_extension` reference. If using it as a local replacement, preserve the
   identity expected by the project and make sure Studio resolves the local
   fork rather than the cached package.
4. In Simplicity Studio's SDK Extensions settings, add/select the local fork.
   Verify the selected extension version in the project configuration before
   regenerating the project.
5. Keep the fork's changes in Git and document the upstream extension version
   and any local deviations.

Do not copy only a single `.slcc` file into the extension folder. The SLC
component metadata can reference configuration files, scripts, sources,
documentation, and sibling components in the extension tree.

## SLC blocker for FTD plus ICD

In Matter extension 2.9.2, inspect:

```text
slc/component/matter-platform/low-power/matter_icd_core.slcc
```

The installed component currently:

- provides `matter_icd_core` and `matter_icd`;
- requires `ot_stack_mtd` when `matter_thread` is selected; and
- conflicts with `ot_stack_ftd`.

Those constraints prevent Simplicity Studio/SLC from selecting the ICD core
with an FTD OpenThread stack. For this project's single-FTD-image strategy,
the fork needs to change the component relationships so the ICD core can be
selected with `ot_stack_ftd` and does not force a separate MTD library. Remove
or narrow the explicit FTD conflict and replace the unconditional MTD
dependency with a valid Thread-stack requirement/validation for the supported
project configuration. Keep the ICD management dependency and the ICD server
defines intact.

The resulting project should select the FTD OpenThread component/library once.
Runtime mode selection is then made before Thread starts by setting the
appropriate link mode (Router, Full End Device, or Sleepy End Device). Do not
link both the FTD and MTD OpenThread libraries into the image just to obtain
multiple runtime modes unless Silicon Labs explicitly supports that
combination; the goal here is one FTD library with different runtime link
modes.

After changing the `.slcc` relationships:

1. Regenerate the project from the selected local extension and verify SLC
   resolves `matter_icd_core` together with `ot_stack_ftd` without an
   unsatisfied requirement or conflict.
2. Inspect the generated component list and compile definitions to confirm the
   FTD library and ICD server are both present, with no MTD library accidentally
   selected.
3. Build the generated project and inspect the linker map to confirm only the
   intended OpenThread library is linked.
4. Keep a copy of the original `.slcc` file and review the fork's diff whenever
   upgrading the Matter extension; component relationships may change upstream.

Changing SLC metadata only resolves component selection. It does not prove
that every ICD function is compatible with every Thread mode, nor does it
configure the application to select those modes.

## Runtime and Matter data model are separate

Application startup must select the Thread role before OpenThread starts and
before commissioning. This project currently selects Router for mains and
Sleepy End Device for battery in:

```text
matter_thread_soc_thermostat_freertos/matter_2.9.2/third_party/matter_sdk/examples/platform/silabs/MatterConfig.cpp
```

The SDK maps Router to an FTD with router eligibility and Rx-on-when-idle. A
Full End Device is an FTD with router eligibility disabled and Rx-on-when-idle
enabled. Sleepy End Device behavior uses a non-FTD link mode with
Rx-off-when-idle. These are different runtime choices, even when the image was
built with the FTD library.

Matter ICD support is independent of those Thread roles. `matter_icd_core`
enables the ICD server at build time; this project also has ICD management
cluster data in its generated ZAP model. ZAP output and the component set are
build-time choices. A runtime Thread-role change does not add/remove the ICD
cluster or turn Matter ICD behavior on/off by itself. If an always-listening
FED profile is intended to be ordinary Matter without ICD, validate how the
SDK initializes the ICD manager and advertises the ICD feature in that
profile; this project currently has no app-level runtime switch for that.

## SIT and LIT configuration

The current project configures a 15-second transport idle interval for SIT.
In `config/app/icd/server/ICDServerBuildConfig.h`, LIT, Check-In Protocol
(CIP), and User Active Mode Trigger (UAT) are disabled. Thus the current build
does not provide a complete LIT profile.

To add LIT, enable and validate the required ICD LIT/CIP/UAT functionality,
configure the appropriate slow poll and idle-mode intervals, and confirm the
ICD management cluster/features in ZAP. The profile must then be tested as a
Matter ICD LIT device. Merely increasing the Thread poll interval does not
make the Matter device LIT-conformant.

## Device profiles and certification questions

| Profile | Thread operation | Matter ICD | Main tradeoff |
|---|---|---|---|
| Mains mesh extender | FTD, router eligible; may attach as REED and be promoted to Router | Not required by the Thread role | Can extend the mesh; always listening and powered from mains |
| Mains low-latency end device | FTD in the FED role; router-ineligible, Rx-on-when-idle | Not required | Low downlink latency, no routing, higher radio power than SED |
| Battery responsive | SED behavior; Rx-off and periodic polling | ICD SIT | Lower power, idle downlink waits for next poll (up to configured interval) |
| Battery extended sleep | SED behavior with long idle interval | ICD LIT with required CIP/UAT support | Longer sleep and lower reachability; requires check-in/active-mode support |

FTD/MTD device type and Router/REED/FED/MED/SED network role are Thread
concepts. Matter ICD SIT/LIT is a separate application protocol behavior. A
Thread SED does not automatically imply Matter ICD, and a FED does not require
ICD. If the product advertises ICD, it must implement and pass the relevant
Matter ICD requirements.

Certification needs confirmation for the exact OpenThread library, Matter
version, product claims, and test path:

- Validate every Thread role the product claims, including Router/REED and FED
  if both mains profiles are supported, and SED/MTD behavior for the battery
  profile. A compiled FTD library name alone does not determine the role to
  certify.
- Validate Matter ICD SIT/LIT only for profiles that expose ICD behavior.
  Thread certification and Matter certification are separate programs.
- Confirm with Silicon Labs whether the selected certified library/inheritance
  path covers the FTD and SED runtime behaviors in this image. Confirm with
  Thread Group or the test lab how multiple selectable roles are represented
  and tested for one product candidate.
- One firmware image does not automatically qualify for one certificate or
  inheritance. Certification scope depends on the modes the product exposes
  and the certification authority's review.

Thread Group's [certification process](https://threadgroup.org/What-is-Thread/Certification)
allows Authorized Test Lab testing or eligible certification inheritance.
The [Matter 1.4 Core Specification](https://csa-iot.org/wp-content/uploads/2024/11/24-27349-006_Matter-1.4-Core-Specification.pdf)
distinguishes Matter ICD behavior from Thread SED behavior.

## Current project status

- The project selects `ot_stack_ftd` and enables Matter ICD core support.
- Application startup currently selects Router for mains and Sleepy End Device
  for battery; the FED profile is not yet selected by the application.
- The battery ICD configuration is SIT. LIT/CIP/UAT remain disabled.
- The local extension fork itself is not part of this repository. Commit and
  distribute that fork separately, or add it as a Git submodule/subtree if the
  team wants the exact SLC metadata changes versioned alongside the project.
