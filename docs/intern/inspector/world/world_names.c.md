# src/inspector/world/world_names.c

This file reads the params of a type and of an entity, and writes the head of a type.

## Functions

| Function | Result |
| --- | --- |
| `world_can_read(s)` | Tells if the source gives each of the 7 calls that read the types and the storage. |
| `world_get_name(call, name)` | Copies `name` of the params with a zero after it. It takes only 1 to 127 bytes, and no backslash. |
| `world_get_id(call, id)` | Reads `id` of the params as a whole number of 64 bits. |
| `world_put_head(w, t)` | Writes the name, the kind, the size, the align and the storage of a type. A kind or a storage past the known ones gives null. |

A name with an escape is refused, since the source compares the bytes of a name as they are.
