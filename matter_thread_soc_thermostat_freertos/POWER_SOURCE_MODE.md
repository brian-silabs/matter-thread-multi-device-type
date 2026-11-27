# Virtual power source mode

This PoC persists the installer's virtual supply selection in the default NVM3
instance. It is intended to emulate the future hardware supply detector and
custom NVM3 user-space configuration.

## State and startup

- The application reserves NVM3 key `0x07FF00` for one versioned mode record.
- If that record is absent, startup writes `mains` as the factory-new default.
- `src/main.cpp` loads the record before calling `SilabsMatterConfig::AppInit()`.
- `MatterConfig.cpp` uses the loaded value before starting the OpenThread task:
  mains selects Thread Router; battery selects Thread Sleepy End Device (Rx-off
  when idle). The Matter ICD server must be enabled in the build for the battery
  mode to provide ICD behavior.
- The first `kCommissioningComplete` event locks the stored source. At
  `kServerReady`, the app also checks the fabric table and repairs the lock if a
  fabric exists but the lock write was interrupted or the app was upgraded.
- The `kFactoryReset` event deletes this application's NVM3 record before the
  Matter reset proceeds. Ordinary fabric removal does not clear the record.

## CLI

The Matter shell is extended from `src/CustomerAppTask.cpp`; generic Matter/CLI
implementation files are not modified.

```text
power-source
power-source mains
power-source battery
```

With no argument, the command prints the selected mode and whether it is locked.
Before commissioning, changing the selection writes NVM3 and requests a
software reboot. The reboot starts Matter and Thread from a clean startup using
the selected Thread mode, then starts normal Matter commissioning/discovery
advertising from that mode. Selecting the already active source does not reboot.

After commissioning, an attempt to select the other source prints an error and
returns without changing NVM3, restarting Matter, or rebooting. Factory reset is
required to select another source.

## SDK boundary and known limitation

The app can select Router versus Sleepy End Device at runtime because the image
is built with the needed OpenThread roles. Matter 2.9.2 initializes its ICD
manager whenever `CHIP_CONFIG_ENABLE_ICD_SERVER` is enabled; this SDK version
does not expose an application runtime switch to skip that initialization for
the mains/Router mode. ICD cluster presence and feature-map data also come from
the generated ZAP model and are static for this image. Therefore this PoC does
not claim that the mains image fully removes ICD behavior or ICD cluster data
from Matter discovery. A complete mutually exclusive Matter advertisement
requires a Matter SDK change that gates ICD manager initialization and the
generated ICD endpoint/feature data using the startup mode (or separate ZAP
models).

The reserved key must be checked against any additional NVM3 users added to the
product. If future storage changes use a separate NVM3 instance or a formally
allocated key range, update `kPowerSourceKey` accordingly.
