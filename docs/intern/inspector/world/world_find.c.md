# src/inspector/world/world_find.c

This file finds the message type of a name, and takes room for values above the descriptions.

## Functions

| Function | Result |
| --- | --- |
| `is_name(t, name)` | Tells if a description has the name. |
| `world_find_type(wd, name, t)` | Walks the types of the source, and keeps the index of the type of the name in `wd->of.type`. Refuses a name that no type of the world has. |
| `world_find_message(wd, name, t)` | Finds the type of the name, and refuses a type that is no message. |
| `world_take_top(wd, len, out)` | Takes `len` bytes, aligned to 8, from the end of the free room for the descriptions, and lowers `describe`. Refuses them as a limit of `describe` when they pass the free room. |
