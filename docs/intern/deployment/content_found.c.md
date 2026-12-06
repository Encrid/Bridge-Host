# src/deployment/content_found.c

This file gives the library the modules that the first look found, so it can refuse the names that no module is.

`get_identity` reads the identity of a slot of `files`, or gives a null pointer for a slot with no module.

## Functions

| Function | Result |
| --- | --- |
| `get_identity` | The identity of the module of a slot, or a null pointer. |
| `content_unfound` | The count of the refused names, from `config_unfound`. |
