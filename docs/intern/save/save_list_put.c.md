# src/save/save_list_put.c

This file writes the lists of a relayed value in the queued form of Bridge.

## The queued form

Past the value, each list that holds items starts at a multiple of 8. Its head gets the offset of the items in the value, and their count.
A head with no mark, or with the mark of an empty list, gets 0 and 0. A field that the type of now added has no mark.
The room of the value grows when the items pass it.

## The items

An item of a struct goes through `relay`, with the description of its type first, then the rest of the saved set.
An item of a scalar keeps its bytes. It needs the same size in the save and now, or the load refuses the value.

## Functions

| Function | Result |
| --- | --- |
| `save_take_was(l, t, item)` | Orders the saved set of a type for the relay of an item: the type of the item first. Gives the count. |
| `relay_items(l, t, saved, now)` | Writes the items of a saved list after the value, in the layout of now. Gives false when the relay refuses, or when a scalar changed its size. |
| `place(l, t, now, h)` | Places the items of the list of one head, and writes the head. |
| `grow(l, t)` | Grows the room of the value for its items. Gives false, and notes it, when no memory is left. |
| `save_put_lists(l, t)` | Places each list of the value. `tail` ends with the bytes of the value and its items. |
