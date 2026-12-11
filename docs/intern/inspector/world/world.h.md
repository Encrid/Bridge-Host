# src/inspector/world/world.h

This header gives the state of a view of the world, and the functions that read a description and write a value.

| Type | Content |
| --- | --- |
| `world_type_t` | A description in the room: `d`, its head, `at`, its first byte, and `size`, its bytes. |
| `world_item_t` | A field that is written: the field, the description of its declared type, and the size of one item. |
| `world_t` | The request, `used`, the bytes of the room that the descriptions hold, `depth`, the nesting of the value, and `shown`, the components written. |
| `world_place_t` | Where an entity is: its id, its table, its row, and `found`. |

`WORLD_DEPTH_MOST` is 8, the most types that a value nests. `WORLD_NAME_MOST` is 128, the room for a name with its zero.
`WORLD_NONE` is 1: what `world_describe` gives when the world holds no such type.
The header asserts a little-endian target, since a value of an enum or a bitmask is read from its first bytes.
