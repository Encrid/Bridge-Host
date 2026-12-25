# include/save/bridge_host_save.h

This header gives the save of a world in bytes that keep the description of each type. A load meets a changed type through the relay of Bridge, as a reload of a module does.
A host links `save.a`, and gives the world through callbacks. The part opens no file.

## The format

Each number is little endian, of a fixed width. Each name is in a description of `bridge_describe`.

| Part | Content |
| --- | --- |
| Head | The magic `BHSAVE` and 2 zero bytes. The version, the flags 0, the count of the types and the count of the entities. The bytes of the whole save, in 8 bytes. |
| Types | For each type, by name: the count of its descriptions. Then each one: its count of bytes in 4 bytes, then the bytes of `bridge_describe`. |
| Entities | Each saved id, in 8 bytes, from the smallest. |
| Columns | For each type, the count of its rows. Then each row, by id: the place of its entity, the bit of a toggle, the value, then the items of its lists and texts. |
| End | FNV-1a of 64 bits, of each byte before it. |

The first description of a type is its own. The others describe each struct, enum and bitmask that its fields hold, at any depth.

A description keeps its size in `struct_size`, so a later Bridge relays it: from 32 bytes to the size that Bridge knows. A larger one refuses the load.

The value is the bytes of the row, in the layout of its description. Its lists follow it in the order of its fields, at any depth: a count of items in 4 bytes, then the items.
A text is a list of bytes. An item of a list has the size of its type, in the layout of the descriptions of the save.
The heads of the lists in the value are as Bridge keeps them in a row. A load reads the items after the value, not the heads.

A save of Bridge v0.13.0 or later loads: its texts are in this form, and it has no list field.
The bit of a toggle is 1 byte, 0 or 1. A row of another storage has no bit.

The place of the singleton entity, id 0, is `UINT32_MAX`. A tag holds no field: its row tells only that the entity has it.
The order is fixed, so a world saved 2 times gives equal bytes.

The save is binary only. A person reads a saved world through the inspector, as JSON.
A text form is not used. Add it only if a game needs saves that a person merges: that is a format of content, not a save.

## SAVE_VERSION

`SAVE_VERSION`, 1, is the version that this library writes and reads. A load refuses each other version.

## SAVE_WHY_MOST

`SAVE_WHY_MOST`, 192, is the size of `why`.

## SAVE_NAME_MOST

`SAVE_NAME_MOST`, 255, is the most bytes of the name of a type in a save.

## SAVE_LOST_MOST

`SAVE_LOST_MOST`, 240, is the room for the text of the losses of one type, with its ending zero.
Bridge cuts a longer text at 239 bytes. So a text of 239 bytes can lack a loss, and the load refuses it. A text of 238 bytes or fewer is complete.

## SAVE_NONE

`SAVE_NONE`, `UINT32_MAX`, is what `find_type` gives when the world has no type of that name.

## save_ids

`enum save_ids` tells the ids of a load.

| Value | The load |
| --- | --- |
| `SAVE_KEEP_IDS` | Spawns each entity at its saved id. A saved id that the world cannot place refuses the load, and the target makes no entity. |
| `SAVE_NEW_IDS` | Spawns each entity at an id of the world. |

## save_type_t

`save_type_t` tells one type by its descriptions, as `bridge_describe` writes them.

| Field | Content |
| --- | --- |
| `described` | The descriptions: the first is of the type. The others are of each struct, enum and bitmask that the type holds, at any depth. |
| `described_count` | The count of `described`, 1 or more: *The limits of a type*. |
| `pad` | Unused. |

The kind, the storage, the size and the fields come from the first description.

## save_row_t

`save_row_t` gives one row of a type: the `id` of its entity, and its `value`, in the size of the type.
For a toggle, `on` tells if the component is on. Other storages ignore it. `pad` is unused.

## save_bytes_t

`save_bytes_t` gives bytes: `at` points at the first, and `len` is their count.

## save_source_t

`save_source_t` gives the world to a save.

| Field | Content |
| --- | --- |
| `count_types` | Gives the count of the types. |
| `get_type` | Gives a type by its index. |
| `count_rows` | Gives the count of the rows of a type. |
| `get_row` | Gives a row of a type by its index. |
| `get_list` | Gets the items of a list field or a text field of a row by `ref`. It names the entity, 0 for the singleton, the index of the type, and the offset of the head. Gives their count, and writes where they lie. |
| `ud` | The value that each call gets. |
| `only` | The ids to save, or null for the whole world. |
| `only_count` | The count of `only`. |
| `pad` | Unused. |

A save of chosen ids holds no singleton.

The value that `attach` gets holds its lists in the queued form of `bridge_edit_t` of Bridge.
The items of each list that is not empty follow the value, each list from a multiple of 8. `at` of its head is their distance from the start of the value, and `count` their count.
An empty list has the head 0 and 0.

Each list keeps the items of the save, carried to the layout of now. The items of a struct type pass through `relay`, and scalars keep their bytes.
A list whose items now have another size, with no struct to relay them, refuses the load.

## save_target_t

`save_target_t` gives the world to a load.

| Field | Content |
| --- | --- |
| `find_type` | Gets a name and its length. Gives the index of the type, or `SAVE_NONE`. |
| `get_type` | Gives a type by its index. |
| `relay` | Writes a saved value in the layout of the world, as `bridge_relay` does, and gives the same results. |
| `spawn` | Makes `count` entities. With `keep`, `ids` holds the saved ids, and the target makes each one at its id, or none. Without it, the target writes a new id into each item of `ids`. Gives how many it made: `count`, or fewer when it refuses. |
| `attach` | Attaches `value` to an entity, in the queued form of Bridge. The singleton has id 0. Gives false when it refuses. |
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
| `cuts` | The references that pointed outside the save, and that the load set to 0. |
| `why` | The reason of a refusal. |
| `lost` | The losses of the load, each in quotes, with a comma between two. A text past 191 bytes is cut. |
| `cut` | The fields whose reference was cut, each one time, named as a loss is: `'game:Body.aim.at'`. A text past 191 bytes is cut. |

After a refusal, the counts tell what the load did before it.

## save_reads_t

`save_reads_t` holds the reads of a world of Bridge. Each call takes and gives what its namesake in Bridge does.
A host gives `bridge_count_types`, `bridge_describe`, `bridge_list_tables`, `bridge_table_types`, `bridge_read_column`, `bridge_read_cells` and `bridge_read_list`.
Its fields `count_types`, `describe`, `list_tables`, `table_types`, `read_column`, `read_cells` and `read_list` match the inspector.
Each is the call of the same name in `docs/extern/inspector/bridge_host_inspector.h.md`, *inspector_source_t*.
`ud` is the value that each call gets.

## save_writes_t

`save_writes_t` holds the writes of a world of Bridge, for a load. Each call takes and gives what its namesake in Bridge does.
A host gives `bridge_spawn`, `bridge_spawn_at`, `bridge_write` and `bridge_relay`.

| Field | Content |
| --- | --- |
| `spawn` | Writes `count` new ids. Gives 0, or 1 when it refuses. |
| `spawn_at` | Makes an entity at each of `count` ids, each in a range of the world, or none. Gives 0, or 1 when it refuses. |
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

With `SAVE_NEW_IDS`, the target spawns each entity as the module of `identity`, one id at a time.
With `SAVE_KEEP_IDS`, it makes every entity at its saved id in one `spawn_at`, which needs each id in a range: `docs/usage/host.md`, *The world*.
It copies each value and the items of its lists that follow it. It sends at most `changes` edits in each list: a barrier, with its observers.
An edit holds its lists, so a value with long lists takes more room than its size, and the target grows its room for it.
A row of a toggle that is off is an attach, then a toggle edit that turns it off.

Bridge checks each list whole. A refused list writes nothing of it, but the lists before it stay.
After a refusal of the target, the `why` of the open tells its reason, and the sink of Bridge tells the reason of Bridge.

The writes change the world under the rows of the open. Save first, then load, or open the world again.

## save_world_close

`save_world_close` frees a world. It takes null.

## Messages of the open

For 4 faults, `save_world_open` writes the reasons of the inspector. They name the count of the types, a description, the depth and the tables.
They are in `docs/extern/inspector/bridge_host_inspector.h.md`, *Messages of the protocol*. It writes these other reasons into `why`:

- `no memory`
- `the source refused the types of a table`
- `the source gave a type past the count`
- `the source refused a column`
- `the source refused the cells of a type`
- `the source changed while it was read`
- `the world holds more than 2^32 rows`
- `the source refused a list or a text of a row`

## Messages of the target

`save_world_target` and its target write these reasons into the `why` of the open:

- `no memory`
- `changes is 0, and a list holds 1 edit or more`
- `Bridge refused a spawn: its sink tells why`
- `Bridge refused a list of edits: its sink tells why`

## The limits of a type

A save and a load check the descriptions of a type before they use them. A type that breaks a limit is a bad description:

- Each list, text, reference and struct field, with all its items, ends inside its struct. This also holds for a struct of size 0.
- A type holds at most 1 list, text or reference for each 8 bytes of its value.
- A type nests at most 8 types.
- The walks of all types of a save for their lists and texts take at most 67108864 steps. The walks for their references have the same limit.

A walk visits each struct field at each path, and each item of an array of structs. When an item holds no place, the walk skips the rest of the array.
A visit takes 1 step for each field of the struct. A struct field or a list field also takes 1 step for each type of the description. Each 64 bytes of its type name add as many again.

A load uses only the reference fields of the types of the world. So it does not check those of a saved type.
It gives each type of the world a limit of steps of its own.

No limit holds for the rows. For each row, Bridge reads the descriptions of the saved type again, so a forged save can take a long time to load.

## save_size

`save_size` gives the bytes of the save of `s`. It gives 0 in these cases:

- no memory is left,
- a description is bad: *The limits of a type*,
- the source has more than 4294967295 rows.

## save_write

`save_write` writes the save of `s` into `bytes`, and gives its count. It gives 0 when `len` is too small, or when `save_size` gives 0.

## save_load

`save_load` loads a save into the world of `t`, and gives 0. Else it gives 1, and `r->why` tells the reason.

The load meets a changed type through `relay`, the rule of a reload of a module:

- The relay finds each field by its name, in each struct at each depth. A field of the world that the save lacks is zero.
- A saved field that the world lacks is a loss, named by the relay: `'game:Body.at.z'`. So is a saved array longer than the array of the world. Bridge cuts such a name at 199 bytes.
- A renamed field keeps its value when its descriptor states the old name: `bridge_schema.h` of Bridge tells how. With no old name, it is a loss of that name, and its new field is zero.
- A field of another type, as a wider integer, refuses the load. The relay tells the reason in the sink of Bridge.
- An enum or a bitmask keeps its value when it has the same width and each saved constant keeps its value. Another width, or a constant gone or with another value, refuses the load.
- A saved type missing from the world is a loss, by its name. A toggle saved with a row off also is, when the world stores it otherwise.
- Each loss must be in `losses`, and each name of `losses` must be a loss. `lost` gives each loss of the load.

A field of a reference kind holds an entity id, which the load sets after the relay:

- A reference to an entity of the save takes the id that the load gave that entity. With `SAVE_KEEP_IDS`, it is the saved id.
- A reference to an entity outside the save loads as 0, as a reference to a destroyed entity does. `cuts` counts it, and `cut` names its field.
- 0 stays 0.
- A cut is not a loss: `losses` does not name it, as the load knows it only when it writes the value.

The load calls the relay on a zero value of each saved type with rows, before its first spawn. It thus knows each loss before it writes.
The load checks the whole save, the types, the losses and the ids before its first spawn. Thus each fault of the save writes nothing.
A refusal of the target stops the load: the spawns and the values before it stay.

Before the first row of each such type, it also calls `relay` 1 time for each list and text of the saved type. In that value only 1 head is not zero: `at` is 0 and `count` is 1.
`lost` is null in these calls, and the head of now with a count of 1 is the field that the list goes to. So a `relay` of a host carries a head as `bridge_relay` does.

The load relays each field, also of a type whose layout did not change. Each load makes its own map of ids.
A copy of entities into another world is a save and a load with `SAVE_NEW_IDS`, which remaps each reference.
A move is that copy, then a destroy of each source, so it has no call of its own: Minimal.

| Not used | Why | The condition that brings it back |
| --- | --- | --- |
| One copy of a column for a type whose layout did not change | The load has one path for each type, the relay, and no second path to keep. | A profile shows that the relay costs more than that copy. |
| One map of ids across loads, as the `continuous_loader` of EnTT | Each load keeps no state after it, so the same save and world give the same ids. The needs are Deterministic and Minimal. | A game loads parts of one world again and again, such as the sections of a level. |
| A filter of the types of a save, as the `WorldFilter` of Bevy | The caller gives `save_source_t`, so a wrapper of `count_types` and `get_type` filters the types with no change to the save. The needs are Extensible and Minimal. | A game needs a filter of types that a wrapper of `save_source_t` cannot give. |
| A copy or a move between two worlds, as `CopyEntitiesFrom` and `MoveEntitiesFrom` of Unity | A save and a load with `SAVE_NEW_IDS` give the copy, and a destroy of each source gives the move. The need is Minimal. | A profile shows that a save and a load cost more than a copy of the rows. |

## Messages

`save_load` writes these reasons into `why`:

- `ids is <n>: SAVE_KEEP_IDS or SAVE_NEW_IDS`
- `the save has <n> bytes, fewer than its head`
- `the hash of the save differs: it is damaged`
- `not a save: its magic differs`
- `version <n>: this load knows 1`
- `the save states <n> bytes, and has <n>`
- `the save ends inside its types`
- `no memory`
- `type <n> of the save has a bad description`
- `the target gave a bad description of <type>`
- `<type> does not carry to the layout of the world`
- `the items of a list of <type> do not carry to the layout of the world`
- `the losses of <type> pass 238 bytes of text`
- `the losses of <type> do not read: <text>`
- `a loss that the list lacks: <name>`
- `the list names <name>, which the load does not lose`
- `the columns of the save do not fit its bytes`
- `the ids of the save are not in order`
- `the target made <n> of the <n> entities`
- `the target refused a value`
- `the items of a value pass 4294967295 bytes`
- `the target refused the end of the load`
