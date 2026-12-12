# src/save/save_lists.c

This file reads the lists of a saved row, and lists the heads of a type of the world.

## The marks

On the second walk, each list of a row keeps the place of its items in the save. Its head in the saved value gets a mark: `at` is its index in the row, from 1, and `count` its count.
The relay copies the head to its field of now, so the mark tells `save_list_put.c` which saved list each head of now holds.

## Functions

| Function | Result |
| --- | --- |
| `mark(l, head, i, found)` | Keeps the items of a list, and marks its head in the saved value. |
| `save_read_lists(l, t, write)` | Reads the count and the items of each list of a row. On the second walk, keeps and marks each one. Gives false for a fault. |
| `save_count_heads(l, t)` | Counts the lists of the type of the world, and keeps the largest count. Refuses a bad description. |
| `save_take_heads(l, t)` | Lists the heads of the type of the world, for each row of a column. |
