# src/save/save_world_row.c

This file takes the rows for the 2 walks of `save_world_rows.c`: the first walk counts them, and the second one writes them.

## Functions

| Function | Result |
| --- | --- |
| `save_count_rows(w, type, rows)` | Adds the rows to those of the type. Refuses a sum past 32 bits. |
| `save_put_row(w, type, row)` | Writes a row. Refuses a row past the count of the first walk. |
