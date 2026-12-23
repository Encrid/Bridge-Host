# src/save/save_lists.c

This file reads the lists of a saved row, and lists the heads of a type of the world.

## The items of a row

On the second walk, each list of a row keeps the place of its items in the save, by its index in the row. Its head in the saved value gets 0 and 0.
The head in the save is as Bridge kept it in a row. The relay of Bridge refuses a head whose items are not in the value.
`save_list_map.c` tells which saved list each head of now holds.

## Functions

| Function | Result |
| --- | --- |
| `keep(l, head, i, found)` | Keeps the items of a list, and empties its head in the saved value. |
| `save_read_lists(l, t, write)` | Reads the count and the items of each list of a row. On the second walk, keeps each one. Gives false for a fault. |
| `save_count_heads(l, t)` | Counts the lists of the type of the world, and keeps the largest count. Refuses a bad description. |
| `save_take_heads(l, t)` | Lists the heads of the type of the world, for each row of a column. |
