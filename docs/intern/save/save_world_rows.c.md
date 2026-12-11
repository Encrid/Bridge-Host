# src/save/save_world_rows.c

This file walks the rows of the world: the columns of the tables, then the cells of the other types.

## 2 walks

The first walk only counts the rows of each type, with no read of a column or a cell.
The second walk writes each row: its id, the place of its value, and the bit of a toggle.

## Functions

| Function | Result |
| --- | --- |
| `put_row(w, type, row)` | Writes a row. Refuses a row past the count of the first walk. |
| `put_column(w, t, type)` | Counts or writes the rows of one type of a table. A tag has no value. |
| `walk_table(w, t)` | Reads the types of a table, and walks each column. |
| `walk_cells(w, type)` | Counts or writes the cells of a type outside the tables. |
| `save_walk_world(w)` | Walks each table, then each type of a sparse set, a direct index or a singleton. An enum or a bitmask, by the kind of its description, has no rows. |
