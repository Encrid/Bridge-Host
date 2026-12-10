# src/save/save_place.c

This file tells which ids a save keeps, and the place of an id in the list.

## Functions

| Function | Result |
| --- | --- |
| `save_is_wanted(s, id)` | Gives true for each id with no `only`. Else only for a nonzero id that `only` names. |
| `save_compare_ids(a, b)` | Compares 2 ids, for `qsort`. |
| `save_get_place(p, id)` | Gives the place of an id in the sorted list, by a binary search, or `SAVE_SINGLETON` for id 0. |
| `save_plan_free(p)` | Frees the memory of the plan. |
