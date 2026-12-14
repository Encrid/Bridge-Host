# src/manifest/manifest_rules.c

This file holds the rule of each check of `manifest_check`: `docs/extern/manifest/bridge_host_manifest.h.md`, *The values*.
The table `RULES` takes the check as its index. `MANIFEST_CHECK_AUTHOR` allows no value, so each value gives its reason.

The top of a level is `BRIDGE_LEVEL_MOST` of `bridge.h`, so the rule follows Bridge. Its reason names the number 7.
A `static_assert` checks that `BRIDGE_LEVEL_MOST` is 7, so a change of Bridge stops the build until the reason follows it.

The table `GIVEN` holds the value that the host gives when no word states a key. Only `MANIFEST_CHECK_SPLIT` has one, the 1 of one slice.
A key with no such value stays not stated, so the host does not load the module.

## Functions

| Function | Result |
| --- | --- |
| `manifest_give` | Puts the value that the host gives for a check, and gives true. Gives false for a check with no such value. |
| `manifest_get_rule` | The rule of a check. |
