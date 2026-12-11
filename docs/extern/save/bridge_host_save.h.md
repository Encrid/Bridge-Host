# include/save/bridge_host_save.h

This header gives the save of a world in bytes that keep the description of each type. A load meets a changed type through the relay of Bridge, as a reload of a module does.
A host links `save.a`, and gives the world through callbacks. The part opens no file.

## The format

Each number is little endian, of a fixed width. A name is a count of 4 bytes, then its bytes, with no zero.

| Part | Content |
| --- | --- |
| Head | The magic `BHSAVE` and 2 zero bytes. The version, the flags 0, the count of the types and the count of the entities. The bytes of the whole save, in 8 bytes. |
| Types | For each type, by name: the count of its descriptions. Then each one: its count of bytes in 4 bytes, then the bytes of `bridge_describe`. |
| Entities | Each saved id, in 8 bytes, from the smallest. |
| Columns | For each type, the count of its rows. Then each row, by id: the place of its entity, the bit of a toggle, the value and its texts. |
| End | FNV-1a of 64 bits, of each byte before it. |

The first description of a type is its own. The others describe each struct, enum and bitmask that its fields hold, at any depth.
The value is the bytes of the row, in the layout of its description. Its texts follow it in the order of its fields: a count of bytes in 4 bytes, then the bytes.
The bit of a toggle is 1 byte, 0 or 1. A row of another storage has no bit.

The place of the singleton entity, id 0, is `UINT32_MAX`. A tag holds no field: its row tells only that the entity has it.
The order is fixed, so a world saved 2 times gives equal bytes.

## SAVE_VERSION

`SAVE_VERSION`, 2, is the version that this library writes and reads. A load refuses version 1, which had no descriptions and no bits.

## SAVE_WHY_MOST

`SAVE_WHY_MOST`, 192, is the size of `why`.

## SAVE_NAME_MOST

`SAVE_NAME_MOST`, 255, is the most bytes of the name of a type in a save.

## SAVE_LOST_MOST

`SAVE_LOST_MOST`, 240, is the most bytes of the text of the losses of one type, with its ending zero.

## SAVE_NONE

`SAVE_NONE`, `UINT32_MAX`, is what `find_type` gives when the world has no type of that name.

## save_ids

`enum save_ids` tells the ids of a load.

| Value | The load |
| --- | --- |
| `SAVE_KEEP_IDS` | Spawns each entity at its saved id. A saved id that the world holds refuses the load. |
| `SAVE_NEW_IDS` | Spawns each entity at an id of the world. |

## save_type_t

`save_type_t` tells one type by its descriptions, as `bridge_describe` writes them.

| Field | Content |
| --- | --- |
| `described` | The descriptions: the first is of the type. The others are of each struct, enum and bitmask that the type holds, at any depth. |
| `described_count` | The count of `described`, 1 or more. |
| `pad` | Unused. |

The kind, the storage, the size and the fields come from the first description.

## save_row_t

`save_row_t` gives one row of a type: the `id` of its entity, and its `value`, `size` bytes.
For a toggle, `on` tells if the component is on. Other storages ignore it. `pad` is unused.

## save_source_t

`save_source_t` gives the world to a save.

| Field | Content |
| --- | --- |
| `count_types` | Gives the count of the types. |
| `get_type` | Gives a type by its index. |
| `count_rows` | Gives the count of the rows of a type. |
| `get_row` | Gives a row of a type by its index. |
| `get_text` | Gets the bytes of a text field in a value. Gives their count, and writes their place. |
| `ud` | The value that each call gets. |
| `only` | The ids to save, or null for the whole world. |
| `only_count` | The count of `only`. |
| `pad` | Unused. |

A save of chosen ids holds no singleton.

## save_target_t

`save_target_t` gives the world to a load.

| Field | Content |
| --- | --- |
| `find_type` | Gets a name and its length. Gives the index of the type, or `SAVE_NONE`. |
| `get_type` | Gives a type by its index. |
| `relay` | Writes a saved value in the layout of the world, as `bridge_relay` does, and gives the same results. |
| `is_free` | Tells if no entity holds an id. |
| `spawn` | Gets an id to spawn at, or 0 for any id. Gives the id, or 0 when it refuses. |
| `attach` | Attaches a value to an entity. The singleton has id 0. Gives false when it refuses. |
| `put_text` | Writes the bytes of a text into a text field of a value. Gives false when it refuses. |
| `set_on` | Sets the bit of a toggle on an entity, after its `attach`. Gives false when it refuses. |
| `finish` | Ends a load whose values all went to `attach`. A target that queues its values writes the rest here. Gives false when it refuses. |
| `ud` | The value that each call gets. |

The host writes as the module that it names for the load, so Bridge checks the grants of that module.

## save_load_config_t

`save_load_config_t` holds what one load reads.

| Field | Content |
| --- | --- |
| `bytes`, `len` | The save. |
| `losses` | The names of the losses that the load may make. |
| `loss_count` | The count of `losses`. |
| `ids` | `SAVE_KEEP_IDS` or `SAVE_NEW_IDS`. |

## save_result_t

`save_result_t` tells what one load did.

| Field | Content |
| --- | --- |
| `types` | The types of the save. |
| `entities` | The entities that the load spawned. |
| `values` | The values that the load gave to `attach`. |
| `losses` | The losses that the load took from the list. |
| `why` | The reason of a refusal. |
| `lost` | The losses of the load, each in quotes, with a comma between two. A text past 191 bytes is cut. |

After a refusal, the counts tell what the load did before it.

## save_reads_t

`save_reads_t` holds the reads of a world of Bridge. Each call takes and gives what its namesake in Bridge does.
A host gives `bridge_count_types`, `bridge_describe`, `bridge_list_tables`, `bridge_table_types`, `bridge_read_column`, `bridge_read_cells` and `bridge_read_text`.

| Field | Content |
| --- | --- |
| `count_types` | Gives the count of the types, or a negative value. |
| `describe` | Writes the description of a type, by name or by index. Gives its size, 0 for no type, or a negative value. |
| `list_tables` | Writes at most `max` tables. Gives the count of all of them, or a negative value. |
| `table_types` | Writes at most `max` types of a table. Gives the count of all of them, or a negative value. |
| `read_column` | Writes the column of a type in a table. Gives 1, or another value when it refuses. |
| `read_cells` | Writes at most `max` cells of a type outside the tables. Gives the count of all of them, or a negative value. |
| `read_text` | Points at the bytes of a text. Gives 1, or another value when the arena does not hold them. |
| `ud` | The value that each call gets. |

## save_writes_t

`save_writes_t` holds the writes of a world of Bridge, for a load. Each call takes and gives what its namesake in Bridge does.
A host gives `bridge_spawn`, `bridge_alloc`, `bridge_write` and `bridge_relay`.

| Field | Content |
| --- | --- |
| `spawn` | Writes `count` new ids. Gives 0, or 1 when it refuses. |
| `alloc` | Copies bytes into the arena of the module. Gives their place, or -1 when it refuses. |
| `write` | Applies a list of edits in one barrier. Gives 0, or 1 when it refuses the whole list. |
| `relay` | Writes an old value in the layout of now. Gives the bytes of the text of the losses, or -1 when it refuses. |
| `ud` | The value that each call gets. |
| `identity` | The identity of the running module that the load writes as. |
| `changes` | The most edits of one list: `changes` of the config of that module. |

## save_world_t

`save_world_t` holds what `save_world_open` read of a world. Its fields are private.

## save_world_open

`save_world_open` reads each type and each row of the world, and gives a world to save. It gives null when a read fails, and `why` tells the reason.
Each type keeps its description and those of the types that it holds, as Bridge wrote them. The open checks each one before it reads a row.

The rows point into the memory of the world. Open, save and close between 2 phases, with no write between them.

## save_world_source

`save_world_source` gives the source of a world that `save_world_open` read, for `save_size` and `save_write`. Set `only` to save chosen ids.

## save_world_target

`save_world_target` gives in `t` a target that loads into the world of `w` through the writes of `wr`. It gives false when it refuses, and the `why` of the open tells the reason.
The target finds each saved type among the types that the open read, and relays each value through `relay`. A call again replaces the target before it.

The target spawns an id of Bridge for each entity, so a load through it takes `SAVE_NEW_IDS`.
It copies each value, and sends at most `changes` edits in each list: a barrier, with its observers.
When the reserve of ids of the module is empty, it writes its list, and asks again.

Bridge checks each list whole. A refused list writes nothing of it, but the lists before it stay.
After a refusal of the target, the `why` of the open tells its reason, and the sink of Bridge tells the reason of Bridge.

The writes change the world under the rows of the open. Save first, then load, or open the world again.

## save_world_close

`save_world_close` frees a world. It takes null.

## Messages of the open

`save_world_open` writes these reasons into `why`:

- `no memory`
- `the source refused the count of the types`
- `the source refused a description, or gave a bad one`
- `a type nests more than 8 types deep`
- `the source refused the list of the tables`
- `the source refused the types of a table`
- `the source gave a type past the count`
- `the source refused a column`
- `the source refused the cells of a type`
- `the source changed while it was read`
- `the world holds more than 2^32 rows`
- `a text lies outside the arena, or the source refused it`

## Messages of the target

`save_world_target` and its target write these reasons into the `why` of the open:

- `no memory`
- `changes is 0, and a list holds 1 edit or more`
- `Bridge picks the id of each spawn: load with SAVE_NEW_IDS`
- `Bridge gave no id to spawn, even after a barrier`
- `Bridge refused a list of edits: its sink tells why`
- `Bridge refused the copy of a text: its sink tells why`
- `a row of <type> is off, and Bridge writes no bit of a toggle yet`

## save_size

`save_size` gives the bytes of the save of `s`, or 0 when no memory is left.

## save_write

`save_write` writes the save of `s` into `bytes`, and gives its count. It gives 0 when `len` is too small, or when no memory is left.

## save_load

`save_load` loads a save into the world of `t`, and gives 0. Else it gives 1, and `r->why` tells the reason.

The load meets a changed type through `relay`, the rule of a reload of a module:

- The relay finds each field by its name, in each struct at each depth. A field of the world that the save lacks is zero.
- A saved field that the world lacks is a loss, named by the relay: `'game:Body.at.z'`. So is a saved array longer than the array of the world.
- A renamed field is a loss of its old name, and its new field is zero: the relay matches no field by a former name.
- A field of another type, as a wider integer, refuses the load. The relay tells the reason in the sink of Bridge.
- An enum or a bitmask keeps its value when each of its constants keeps its value, even on a wider integer.
- A saved type missing from the world is a loss, by its name. A toggle saved with a row off also is, when the world stores it otherwise.
- Each loss must be in `losses`, and each name of `losses` must be a loss. `lost` gives each loss of the load.

The load calls the relay on a zero value of each saved type with rows, before its first spawn. It thus knows each loss before it writes.
The load checks the whole save, the types, the losses and the ids before its first spawn. Thus each fault of the save writes nothing.
A refusal of the target stops the load: the spawns and the values before it stay.

## Messages

`save_load` writes these reasons into `why`:

- `ids is <n>: SAVE_KEEP_IDS or SAVE_NEW_IDS`
- `the save has <n> bytes, fewer than its head`
- `the hash of the save differs: it is damaged`
- `not a save: its magic differs`
- `version <n>: this load knows 2`
- `the save states <n> bytes, and has <n>`
- `the save ends inside its types`
- `no memory`
- `type <n> of the save has a bad description`
- `the target gave a bad description of <type>`
- `<type> does not carry to the layout of the world`
- `the losses of <type> pass 239 bytes of text`
- `the losses of <type> do not read: <text>`
- `a loss that the list lacks: <name>`
- `the list names <name>, which the load does not lose`
- `the columns of the save do not fit its bytes`
- `the ids of the save are not in order`
- `id <n> is taken`
- `the target refused the spawn of entity <n>`, with the place of the entity in the save
- `the target refused a value`
- `the target refused the end of the load`
