# src/save/save_rows.c

This file writes the column of one type: its rows, by the id of their entity.

## Functions

| Function | Result |
| --- | --- |
| `compare_pairs(a, b)` | Compares 2 pairs by their ids, for `qsort`. |
| `put_value(p, d, value, out)` | Writes the bytes of a value, then the length and the bytes of each text, in the order of the list of the plan. |
| `take_pairs(s, type, pairs)` | Takes the kept rows of a type, sorted by id. Gives their count. |
| `save_put_column(p, type, out)` | Lists the texts of the type, then writes the count of the rows, and the place and the value of each. A row of a toggle also writes its bit, 1 byte, after its place. |
