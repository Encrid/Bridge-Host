# src/save/save_list_head.c

This file adds the head of a list field to the walk of `save_texts.c`.

## The items

The type of the items is a name in the field. A scalar has its given name, as `uint16_t`, and its size. Another type is a struct, an enum or a bitmask of the set of the type.
A name that is neither, a room of 0, or a room past the end of the struct makes the list bad.

## Functions

| Function | Result |
| --- | --- |
| `save_given_size(name, len)` | Gives the size of a scalar by its given name, or 0. |
| `find_item(t, name, len)` | Gives the index of a type in the set of `t` by its name, or `SAVE_NONE`. |
| `save_add_head(x, at, size, item)` | Writes the 3 words of a head into the list of the walk, when it has one, and counts it. For a walk of references it writes only the place. A walk with no room for one more head is bad. |
| `save_add_list(x, d, f, base)` | Checks a list field, then adds its head. |
