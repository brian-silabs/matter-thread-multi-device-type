# Power-source mode corner cases

This note records edge cases identified while implementing the virtual power
source behavior. It describes impacts and possible fixes; it does not add SDK
changes.

| Corner case | Impact | Possible fix |
| --- | --- | --- |
| Not every Matter factory-reset entry point posts `kFactoryReset`. `Server::ScheduleFactoryReset()` posts it, but the generic Matter shell command and the app button path call `ConfigurationMgr().InitiateFactoryReset()` directly. | Without a common hook, the custom NVM3 record survives those direct resets. Matter becomes factory new, while the application still considers the supply mode locked and rejects a different source. | Applied in the Matter SDK extension at `matter_2.9.2/third_party/matter_sdk/src/platform/silabs/ConfigurationManagerImpl.cpp`: `InitiateFactoryReset()` now posts `kFactoryReset` before scheduling reset work, so app listeners process it before Matter state is erased or the device reboots. |
| The last fabric can be removed without a Matter factory reset. | Clearing the power-source record on every `OnFabricRemoved` would allow a source change after ordinary fabric removal, contrary to the requirement that only factory reset unlocks the mode. | Keep fabric removal separate from factory reset. Clear the record only on an explicit factory-reset signal/path. |
| The commissioning-complete event and the persistent lock write may be interrupted by power loss. | A fabric may be stored while the custom record still says the mode is unlocked. | Reconcile the lock against the fabric table at `kServerReady`; also check for existing fabrics before accepting a CLI change if the command can run before that event. |
| The NVM3 record is corrupt or has an unsupported version. | Silently defaulting to mains could start a commissioned device with the wrong Thread role. | Fail closed and report a storage/configuration error. Recover only through a deliberate service procedure or Matter factory reset. |
| A pre-commissioning source change cannot safely mutate the live Thread role in place. | The current stack may already have started with the previous role, so changing only a variable would leave Thread and Matter behavior inconsistent. | Persist the new choice, then reboot and apply it before `StartThreadTask()`; do not reboot for a rejected post-commissioning change. |
| One Matter image contains ICD support, while the generated ICD endpoint/feature data are static. | Router mode can still initialize the ICD manager and expose ICD data/advertising even though Thread runs as a Router. | A complete solution needs a Matter SDK runtime gate for ICD manager initialization and discovery, plus a supported way to select the endpoint/feature model at startup. Otherwise use separate generated Matter models/images. |
| The application reserves an NVM3 object key directly. | A future SDK component could use the same key and overwrite or misread the record. | Allocate the key through the product's NVM3 key map or a dedicated user key range, and check it against all enabled NVM3 users. |

The reset-event hook is an intentional, tracked SDK extension change. It covers
generic Matter CLI and application button reset paths that bypass the existing
server reset event.
