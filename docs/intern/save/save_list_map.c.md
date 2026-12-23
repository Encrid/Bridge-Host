# src/save/save_list_map.c

This file finds the saved list that each list field of now holds.

## The probe of a list

Bridge matches the fields of a type by name, at each depth, and only its relay knows the result. So the load asks the relay.
For each list of the saved type, it relays a zero value in which only the head of that list counts 1 item. The head of now that counts an item is the field of that list.
The item is in the value, since each list field has room for 1 item or more. Thus the relay of Bridge accepts it.

The load does this 1 time for each type with rows, before its first row. A list of now that no saved list gives has `SAVE_NONE`.

## Functions

| Function | Result |
| --- | --- |
| `map_head(l, t, r, i)` | Relays the probe of the saved list `i`, and writes `i` for the head of now that it reaches. Gives false when the relay refuses. |
| `save_map_heads(l, t)` | Fills `from` for each head of now. Gives false when the relay refuses. |
