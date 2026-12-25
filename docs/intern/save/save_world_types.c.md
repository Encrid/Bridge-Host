# src/save/save_world_types.c

This file reads each type of the world into a `save_type_t`.

## Functions

| Function | Result |
| --- | --- |
| `check_texts(w)` | Checks each type as a save does: `save_type.c`. Takes the room for the longest list. |
| `save_take_types(w)` | Counts the types, reads each description, builds the sets, and checks the texts. |
