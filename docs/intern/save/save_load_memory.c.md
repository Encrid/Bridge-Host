# src/save/save_load_memory.c

This file holds the memory of one load: it takes the rooms, then frees them.
`save_take_memory` runs 2 times: the size of a value of the world is known only after the types are found.

## Functions

| Function | Result |
| --- | --- |
| `take_tail(l)` | Takes the value of the world, the references, the heads of now and the saved list of each one. Then it takes the items of a row, and the saved set for an item. Gives false when no memory is left. |
| `save_take_memory(l)` | Takes the lists and the saved value on the first call, and the rooms of `take_tail` on the second. |
| `save_free_load(l)` | Frees each room of the load. |
