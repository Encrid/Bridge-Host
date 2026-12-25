# src/save/save_type.c

This file checks 1 type of a source, for a save and for the open of a world.

## Functions

| Function | Result |
| --- | --- |
| `save_count_type(t, steps)` | Checks the descriptions of the type, and walks its lists and its references. Gives the count of its lists, or `SAVE_NONE` for a bad description. `steps` keeps the steps of both walks for the next type. |
| `save_is_deep(t)` | Tells if a type nests more than `SAVE_DEPTH_MOST` types, so that the open names this reason. |
