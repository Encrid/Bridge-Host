# src/save/save_world_types.c

This file reads each type of the world into a `save_type_t`.

## Functions

| Function | Result |
| --- | --- |
| `check_texts(w)` | Lists the texts of each type to check it. Takes the room for the longest list. |
| `save_take_types(w)` | Counts the types, reads each description, builds the sets, and checks the texts. |
