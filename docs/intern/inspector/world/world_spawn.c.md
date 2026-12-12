# src/inspector/world/world_spawn.c

This file serves `world.spawn`. The ids take the rows of the inspector.

## Functions

| Function | Result |
| --- | --- |
| `take_count(call, count)` | Reads `count`, 1 when the params do not name it. Refuses 0, and a count past the rows. |
| `put_ids(call, ids, count)` | Writes the ids. |
| `world_run_spawn(call)` | Refuses a read-only inspector, then reads the count, and spawns the entities. |
