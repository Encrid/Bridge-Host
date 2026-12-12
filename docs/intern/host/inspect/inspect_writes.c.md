# src/host/inspect/inspect_writes.c

This file gives the changes of the world, and the reads of the systems.

## Functions

| Function | Result |
| --- | --- |
| `inspect_write(ud, identity, edits, count)` | Calls `bridge_write`. |
| `inspect_spawn(ud, identity, ids, count)` | Calls `bridge_spawn`. |
| `inspect_list_systems(ud, out, max)` | Calls `bridge_list_systems`. |
| `inspect_system_terms(ud, system, out, max)` | Calls `bridge_system_terms`. |
| `inspect_system_after(ud, system, out, max)` | Calls `bridge_system_after`. |
