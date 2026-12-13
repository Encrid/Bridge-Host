# src/host/inspect/inspect_switch.c

This file gives the switch of the systems: it turns a system off or on, and tells its state.

## Functions

| Function | Result |
| --- | --- |
| `inspect_set_system(ud, system, on)` | Calls `bridge_set_system`. |
| `inspect_system_on(ud, system)` | Calls `bridge_system_on`. |
