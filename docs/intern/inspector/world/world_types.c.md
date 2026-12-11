# src/inspector/world/world_types.c

This file writes `world.types`.

## Functions

| Function | Result |
| --- | --- |
| `put_listed(wd, index, first)` | Writes the index and the head of one type. The world holds a type at each index below the count, so no type there is a bad description. |
| `world_run_types(call)` | Reads the page, then the count of the types, then writes the head of each type of the page. |

The room of the descriptions starts again at each type, so a page of 64 types needs room for one description only.
