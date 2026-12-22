# src/inspector/world/world_system_put.c

This file reads the list of the systems, and writes the head of one system.

## Functions

| Function | Result |
| --- | --- |
| `put_events(w, events)` | Writes the name of each event that the mask holds, from the lowest bit. |
| `world_put_system(w, row, index)` | Writes the index, the module, the name, the phase or null, the level and the events of a row. The caller ends the object. |
| `world_get_systems(call, count)` | Reads the systems and the observers into the rows. Refuses a source that refuses. More rows than the room holds are a limit of `rows`. |
| `world_get_system(call, index, count)` | Reads `index` and the list, and refuses an index past the list. |
