# src/save/save_rows.c

This file writes the column of one type: its rows, by the id of their entity.

## Functions

| Function | Result |
| --- | --- |
| `compare_pairs(a, b)` | Compares 2 pairs by their ids, for `qsort`. |
| `put_value(p, type, row, out)` | Writes the bytes of a value. Then, in the order of the list of the plan, it writes each list and text: its count, then its items. |
| `take_pairs(s, type, pairs)` | Takes the kept rows of a type, sorted by id. Gives their count. |
| `save_put_column(p, type, out)` | Lists the lists and texts of the type, then writes the count of the rows, and the place and the value of each. A row of a toggle also writes its bit, 1 byte, after its place. |
