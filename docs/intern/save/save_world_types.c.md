# src/save/save_world_types.c

This file reads each type of the world into a `save_type_t`.

## Functions

| Function | Result |
| --- | --- |
| `take_type(w, index)` | Reads the description of a type, flattens its fields, and keeps its name. On the second read, it writes the type. |
| `walk_types(w)` | Reads each type. Refuses a second read that passed the room of the first. |
| `save_take_types(w)` | Counts the types, reads them once to count, takes the memory, and reads them again. |
