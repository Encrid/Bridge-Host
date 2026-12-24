# src/save/save_sets.c

This file reads the types of a save: for each one, its descriptions.

## Functions

| Function | Result |
| --- | --- |
| `measure(l)` | Steps past each type once, to count the buffers and the bytes of the arena. Refuses a type with no buffer, or a count past the bytes. |
| `take_type(l, t)` | Checks the buffers of a type and lists its lists. All types share the steps of `l`. Keeps its name, storage and size, the largest value and list of lists, and the largest set. |
| `copy_type(l, t, set, at)` | Copies each buffer of a type into the arena at a multiple of 8, then takes the type. |
| `save_read_types(l)` | Measures the types, steps past the ids, takes the memory, and copies each type. |

The arena copies the buffers, since a save in the memory of a caller has no alignment.
