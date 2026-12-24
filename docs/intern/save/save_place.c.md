# src/save/save_place.c

This file tells which ids a save keeps, and the place of an id in the list. It also checks the types of the source.

## Functions

| Function | Result |
| --- | --- |
| `save_is_wanted(s, id)` | Gives true for each id with no `only`. Else only for a nonzero id that `only` names. |
| `save_compare_ids(a, b)` | Compares 2 ids, for `qsort`. |
| `save_get_place(p, id)` | Gives the place of an id in the sorted list, by a binary search, or `SAVE_SINGLETON` for id 0. |
| `save_plan_check(p)` | Checks the descriptions of each type, with its lists and its references, and takes the room for the longest list of lists. Gives false for a bad type or no memory. |
| `save_plan_free(p)` | Frees the memory of the plan. |

A bad type of the source thus gives a save of 0 bytes, as no memory does.
