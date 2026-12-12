# src/save/save_world_sets.c

This file builds the set of each type of the world: its own description, then the one of each type that its fields name.

## The sets

The set of a type follows each struct, enum and bitmask field at each depth. It also follows each list whose items are a declared type. It holds each type once.

`marks` holds a stamp for each type and a list after it. A stamp of `type + 1` tells that the set holds it.
A walk first counts the sets, then a second walk writes them into the memory that it took.
A named field whose type the world lacks refuses the open.

## Functions

| Function | Result |
| --- | --- |
| `find_index(w, d, f)` | Gives the index of the type that a field names, or `SAVE_NONE`. |
| `add_fields(w, type, len, d)` | Adds each named type of a description to the list, once. |
| `close_over(w, type)` | Gives the list of the set of a type, and its length. |
| `walk_sets(w)` | Counts the sets, or writes them and the types once the memory is there. |
| `save_take_sets(w)` | Counts, takes the memory, and writes the sets and the types. |
