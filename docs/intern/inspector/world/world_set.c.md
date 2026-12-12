# src/inspector/world/world_set.c

This file serves `world.set`. It reads the value that the entity carries, writes the JSON over it, and attaches the result.
The inspector cannot copy a list or a text, so `world.set` refuses a type that holds one: `docs/extern/inspector/bridge_host_inspector.h.md`.

## Functions

| Function | Result |
| --- | --- |
| `find_heap(wd, t)` | Refuses a type with a list or a text in it, or in a type that it nests. |
| `read_row(wd, id)` | Finds where the entity lies, and points `wd->base` at its value in the column. |
| `read_value(wd, t, id)` | Refuses a tag and a type with a heap. Then it points `wd->base` at the value of the cell or of the row, and refuses an entity that does not carry the type. |
| `world_run_set(call)` | Finds the target, reads its value, builds the new value over it, and attaches it. |
