# src/manifest/manifest_list.c

This file takes the list keys of a module: `read`, `write` and `losses`.

`manifest_take_list` finds the value with `manifest_find_value`. `make_names` gives the names of a list, each name one time: `docs/intern/manifest/manifest_names.c.md`.
For `losses`, the word `none` gives the count `BRIDGE_NONE`.
`put_names` writes the names and their count into the fields of the key. The block of the names goes into the `manifest_made_t`.
If the list finds no memory, `manifest_take_list` tells `MANIFEST_TOLD_NO_MEMORY` for the key 1 time.

## Functions

| Function | Result |
| --- | --- |
| `make_names` | The names of a list value. It sets `lost` when it finds no memory. |
| `put_names` | Writes a list into the config. |
| `manifest_take_list` | Gives true when the host or the manifest states the key. Gives false when a block of the list is refused, and the config gets no list. |
