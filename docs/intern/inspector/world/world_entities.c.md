# src/inspector/world/world_entities.c

This file reads the tables, and writes `world.entities`.

## Functions

| Function | Result |
| --- | --- |
| `world_take_tables(call)` | Reads the tables into the rows. Gives their count, or the code of an error when the source refuses or gives more than the rows. |
| `put_ids(call, t, at, page)` | Writes the ids of a table that lie inside the page. `at` is the index of its first id in the whole list. |
| `world_run_entities(call)` | Writes the page, then the count of the ids of each table. |

`put_ids` starts at the first id of the page, so a large table costs only the ids that it writes.
A count past 32 bits gives `UINT32_MAX`.
