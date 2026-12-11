# src/save/save_world.c

This file gives the world that the open read as a `save_source_t`.

## Functions

| Function | Result |
| --- | --- |
| `count_types(ud)` | Gives the count of the types. |
| `save_world_get_type(ud, type)` | Gives a type by its index. The target of the world uses it too. |
| `count_rows(ud, type)` | Gives how many rows a type has. |
| `get_row(ud, type, row)` | Gives a row of a type. |
| `save_world_source(w)` | Gives the source, with no `only`. |
