# src/host/inspect/inspect_views.c

This file gives the reads of the modules, the profile and the usage, and the whole source.

## Functions

| Function | Result |
| --- | --- |
| `list_modules(ud, out, max)` | Calls `bridge_list_modules`. |
| `profile(ud, out, max)` | Calls `bridge_profile`. |
| `usage(ud, used, most)` | Calls `bridge_usage`. |
| `module_usage(ud, out, max)` | Calls `bridge_module_usage`. |
| `inspect_get_source(w)` | Gives the whole source: each read of the world, and the writes of `inspect_writes.c`. The identity of the config alone makes the inspector read only. |
