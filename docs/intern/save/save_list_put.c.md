# src/save/save_list_put.c

This file writes the lists of a relayed value in the queued form of Bridge.

## The queued form

Past the value, each list that holds items starts at a multiple of 8. Its head gets the offset of the items in the value, and their count.
A head with no saved list, or with an empty one, gets 0 and 0. A field that the type of now added has no saved list: `save_list_map.c`.
The room of the value grows when the items pass it.
A head gives the place of its items in 32 bits, so a value with its items holds at most 4294967295 bytes.

## The items

An item of a struct goes through `relay`, with the description of its type first, then the rest of the saved set.
An item of a scalar keeps its bytes. It needs the same size in the save and now, or the load refuses the value.

## Functions

| Function | Result |
| --- | --- |
| `save_take_was(l, t, item)` | Orders the saved set of a type for the relay of an item: the type of the item first. Gives the count. |
| `relay_items(l, t, saved, now)` | Writes the items of a saved list after the value, in the layout of now. Gives false when the relay refuses, or when a scalar changed its size. |
| `place(l, t, j, h)` | Places the items of the saved list of the head `j` of now, and writes the head. |
| `grow(l, t)` | Grows the room of the value for its items. Gives false, and notes the reason, when no memory is left or when the value is too large. |
| `save_put_lists(l, t)` | Places each list of the value. `tail` ends with the bytes of the value and its items. |
