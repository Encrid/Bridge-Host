# src/inspector/world/world_tables.c

This file serves `world.tables`: each table with a row, its count of rows and its types.

## Functions

| Function | Result |
| --- | --- |
| `put_name(wd, type, first)` | Writes the name of a type from its description. |
| `put_table(wd, row, first)` | Reads the types of the table into the places with `world_take_types`. Writes the id of the table, its count of rows and the name of each type. |
| `world_run_tables(call)` | Reads the page and the tables into the rows, and writes each table of the page. |

The tables stay in the rows, and the types of each table go into the places. Thus a read of the types keeps the list of the tables.
