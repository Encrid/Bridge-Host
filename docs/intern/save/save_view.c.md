# src/save/save_view.c

This file checks the buffers of `bridge_describe` that a save or a world gives, before a read of any field.

## Functions

| Function | Result |
| --- | --- |
| `in_room(at, len, size)` | Tells if the range of `len` bytes at `at` stays within `size`. The sum cannot overflow. |
| `check_fields(d, size)` | Tells if the name and the type name of each field lie inside the buffer, and its kind is a field kind, up to `BRIDGE_FIELD_REF_CASCADE`. |
| `save_view(b)` | Gives the description of a buffer, or null. It needs the head, a start at a multiple of 8, aligned fields, and a name of 1 to 255 bytes. |
| `save_check_type(t)` | Tells if each buffer of a type is a description, and the first one fits in 4 bytes of length. |
| `save_is_named(d, name, len)` | Tells if a description has that name. |

The relay of Bridge checks the layouts. These checks only keep the reads of the save inside each buffer.
