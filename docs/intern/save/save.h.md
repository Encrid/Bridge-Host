# src/save/save.h

This header gives the state of a save and of a load, and the functions of their files.
A `static_assert` refuses a build on a target that is not little endian.

## The save

| Type | Content |
| --- | --- |
| `save_out_t` | The place of the next byte. With no `bytes`, a write only counts. |
| `save_pair_t` | The id and the row of one value, to sort the rows of a type. |
| `save_plan_t` | The source, the types in the order of their names, the sorted ids, and the room for the pairs of the largest type. |

## The load

| Type | Content |
| --- | --- |
| `save_in_t` | The bytes, the place of the next byte, and `bad` once a read ran past the end. |
| `save_field_in_t` | A saved field, and `world`: the index of its field in the world, or `SAVE_NONE`. |
| `save_type_in_t` | A saved type, the index of its first field, and `world`: the index of its type in the world, or `SAVE_NONE`. |
| `save_load_t` | The state of one load. It holds the reads, and the saved types and fields. It also holds the new id of each place, the losses taken, and the room for one value. |

`SAVE_HEAD` is 32, the bytes of the head. `SAVE_HASH` is 8. `SAVE_SINGLETON` is the place of id 0. `SAVE_KINDS` is the count of the field kinds, with 0.
