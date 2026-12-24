# src/save/save_plan.c

This file plans a save: the order of the types and the list of the ids.

## The order

The types go by the name of their first description, byte by byte, by an insertion sort: a world has few types.
The ids are each id of a row that `only` keeps, except 0, sorted and with each copy removed.
The plan takes the room for the pairs once, for the count of all the rows, so the writing takes no memory.

## Functions

| Function | Result |
| --- | --- |
| `is_after(p, a, b)` | Tells if the name of type `a` sorts after the name of type `b`. |
| `order_types(p)` | Sorts the indexes of the types by name. |
| `add_rows(p, s, type, kept)` | Adds the id of each kept row of a type. |
| `take_ids(p, s)` | Takes the ids and the room for the pairs. Gives false when no memory is left, or for more than 4294967295 rows. |
| `save_plan_take(p, s)` | Checks the types, then plans the save. Gives false for a bad type, for too many rows, or when no memory is left. |
