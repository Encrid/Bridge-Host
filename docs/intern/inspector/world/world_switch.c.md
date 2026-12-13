# src/inspector/world/world_switch.c

This file serves `world.switch`, which turns a system or an observer off or on, and writes the state of a system for `world.system`.

## Functions

| Function | Result |
| --- | --- |
| `world_put_switch(call, system)` | Writes `on` from `system_on` of the source. Refuses a result that is not 0 or 1. |
| `take_switch(call, index, on)` | Reads the index of a system in the list, and `on`, true or false. |
| `world_run_switch(call)` | Refuses a read-only inspector. Gives the switch to `set_system`, and writes the state that it set. |
