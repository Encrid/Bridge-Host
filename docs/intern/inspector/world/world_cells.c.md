# src/inspector/world/world_cells.c

This file writes the components of an entity that live outside the tables: in sparse sets, in direct indexes, or as singletons.

## Functions

| Function | Result |
| --- | --- |
| `find_cell(wd, type, id, cell)` | Reads the cells of a type into the rows, and points at the cell of the id, or null. |
| `put_cell(wd, type, id)` | Skips a type of the tables or of a toggle. Else it writes the cell of the id, when there is one. |
| `world_put_cells(wd, id)` | Walks each type of the world. |

A singleton has the id 0, so `world.entity` with the id 0 gives each singleton.
