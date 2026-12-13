# src/inspector/world/world.h

This header gives the state of a view of the world, and the functions that read a description and write a value.

| Type | Content |
| --- | --- |
| `world_type_t` | A description in the room: `d`, its head, `at`, its first byte, and `size`, its bytes. |
| `world_item_t` | A field that is written. It holds the field, the description of its declared type, the size of one item, and the kind of a scalar item of a list. |
| `world_names_t` | The finder of the slots of a query: a view, and `code`, the error that a read of the source gave. |
| `world_list_t` | One list as the source gives it: its items, their count, and their room. |
| `world_t` | The request, and `of`, the entity and the type of the component that is written, for the reads of its lists. `base` is the start of its value, and `out` the struct that a take writes. `used` is the bytes of the room that the descriptions hold, `depth` the nesting of the value, and `shown` the components written. |
| `world_place_t` | Where an entity is: its id, its table, its row, and `found`. |

`WORLD_DEPTH_MOST` is 8, the most types that a value nests. `WORLD_NAME_MOST` is 128, the room for a name with its zero.

`WORLD_QUERY_MOST` is 1024, the room for the text of a query with its zero. `WORLD_TERMS_MOST` is 32, the most terms of a query.

`WORLD_NONE` is 1: what `world_describe` gives when the world holds no such type.
`WORLD_UNSIGNED` and `WORLD_EITHER` tell `world_take_int` the sign of a range, beside the size.
The header asserts a little-endian target, since a value of an enum or a bitmask is read from its first bytes.
