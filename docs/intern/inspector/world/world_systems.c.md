# src/inspector/world/world_systems.c

This file serves `world.systems` and `world.observers`, and finds the 3 methods of the systems.

## The list

The 2 methods read one list from Bridge, with the systems and the observers mixed. An observer has no phase.
The method keeps the rows of its kind at the start of the rows, in their order, and pages them.
The place of each row in the list of Bridge goes into `pad`, which Bridge leaves 0. `world.system` takes that place.

## Functions

| Function | Result |
| --- | --- |
| `put_system(w, row, first)` | Writes the head of a kept row, and its count of terms. |
| `run_list(call, observers)` | Reads the page and the list, keeps the systems or the observers, and writes the page. |
| `world_run_systems(call)` | Writes `world.systems`. |
| `world_run_observers(call)` | Writes `world.observers`. |
| `world_find_systems(call, method)` | Gives the method of the systems of the token `method`. It counts the calls that `world.system` needs with no branch for each. `world.switch` needs `list_systems`, `set_system` and `system_on`. Any other method goes on to `world_find_changes`. |
