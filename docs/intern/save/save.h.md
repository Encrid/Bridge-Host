# src/save/save.h

This header gives the state of a save and of a load, and the functions of their files.
A `static_assert` refuses a build on a target that is not little endian.

## The save

| Type | Content |
| --- | --- |
| `save_out_t` | The place of the next byte. With no `bytes`, a write only counts. |
| `save_pair_t` | The id and the row of one value, to sort the rows of a type. |
| `save_plan_t` | The source, the types in the order of their names, the sorted ids, and the room for the pairs of the largest type. `texts` holds the count of the lists of one type, then the 3 words of each head. |

## The load

| Type | Content |
| --- | --- |
| `save_in_t` | The bytes, the place of the next byte, and `bad` once a read ran past the end. |
| `save_type_in_t` | A saved type: its descriptions, name, storage, size, lists, rows and rows off. `world` is its index in the world, or `SAVE_NONE`. `head_count` counts the lists that the type of the world holds. |
| `save_load_t` | The state of one load. It holds the reads, the saved types, their descriptions in an arena aligned to 8, and the heads of the lists. It also holds the new id of each place, and the names of the list that a loss took. Its last rooms hold one saved value, and one value of the world with its lists. Then come the heads of now, and in `from` the saved list of each one. The last rooms are the items of each saved list, and a saved set to relay an item. |
| `save_items_t` | The items of one saved list, and their count. |
| `save_texts_t` | The walk of the lists of one type: the set, the places it writes, the size, the depth, the steps, `bad` and `deep`. |

`stop` of a load is the reason for a value that it cannot write.
`SAVE_HEAD` is 32, the bytes of the head. `SAVE_HASH` is 8. `SAVE_SINGLETON` is the place of id 0.

## The world over the reads

| Type | Content |
| --- | --- |
| `struct save_world` | The reads, the room of `why`, and what the open read: the descriptions, the sets and the types, the tables and the rows. It also holds the room of the target. |

`described` holds the description of each type, by the index of Bridge. `sets` holds the set of each type, one after the other, and `types` points into it.
`marks` serves the build of the sets: a stamp for each type, then a list.

`first` holds the first row of each type, and one more item, so `first[i + 1]` ends the rows of type `i`. `counts` holds the rows of each type.
`SAVE_DEPTH_MOST` is 8, the most types that a type nests. `SAVE_TEXT_WIDTH` is the bytes of a `bridge_text_t`, and of the head of a list. `SAVE_HEAD_WORDS` is 3, the words of a listed head.

`SAVE_STEPS_MOST` is 67108864, the most steps of the walks of 1 save. `SAVE_STEP_NAME` is 64, the bytes of a name that count as 1 step more.
`SAVE_SET_MOST` is 1024, the most descriptions of a type.
`SAVE_LOST_WHOLE` is 238, the most bytes of a text of losses that is complete.
`SAVE_BAD` is the message of a refused or bad description.
