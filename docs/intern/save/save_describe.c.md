# src/save/save_describe.c

This file reads one description of the source, and checks that it holds together.

## Functions

| Function | Result |
| --- | --- |
| `in_room(at, len, size)` | Tells if `len` bytes from `at` end inside `size`, with no overflow. |
| `check_fields(d, size)` | Tells if the name and the type of each field lie inside the description, and its kind is a field kind. |
| `check(d, size)` | Tells if the description holds its head, its fields at a multiple of 4, and its name. |
| `save_describe(w, name, index)` | Asks the size, takes the memory, and reads the description. Gives it, or null with the reason. The caller frees it. |
| `save_copy_text(d, at, len, out)` | Copies a text of the description with a zero after it. Refuses an empty text, or one past 255 bytes. |

The save reads no constant, so the check skips them.
