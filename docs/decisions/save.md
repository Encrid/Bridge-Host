# The save

The question: how does a host save a world of Bridge, or a group of its entities, and load it again after the types change?
State: proposed on 2026-12-10. The owner approved a save part. *8. Conclusion* gives the choice and the forks.

## 0. Where it sits

A game saves its state, a tool saves a level, and a test keeps a world to compare it later.
Bridge holds the state of a world in its storage, and gives no save: research row D2 of Bridge.
Each host of Bridge needs the same save, so it belongs to Bridge-Host, and not to one game.
A solution gives a host one call that writes a world or a group of entities to bytes, and one call that loads them.
It matters now, since Bridge adds the kinds of a reference and the ranges of ids, which a load needs to remap the entities.

## 1. The problem

- The host seam of Bridge reads no component. The module seam has `describe`, but a module cannot attach a type that loads after its `init`.
- A save outlives the build that made it. A field can come, go or grow between the save and the load.
- An entity id is good only in the world that gave it. A load into another world gives new ids, and each reference must follow.
- A component can hold text, which lives in the arena of a module and not in the row.
- A save that loads with another result on another machine breaks need Deterministic.

## 2. What is written

The place of each quote comes first.

```text
Bridge docs/extern/bridge_abi.h.md, *describe*
  "A module uses it for a type whose schema header it does not compile: an editor, a loader of data, a save or a console."
Bridge docs/extern/bridge_abi.h.md, *When a type changes*
  "If another loaded module declares the type, the reload fails, and the record names the other modules."
Bridge docs/intern/abi/abi_relay_fields.c.md, *A field matched*
  "Find the field of that name in what the struct becomes. If there is none, record a loss."
Bridge docs/extern/bridge.h.md, *The losses*
  "A reload fails for a loss that is not in losses, and for a name in losses that it does not lose."
Bridge docs/decisions/reflection.md, *1. The problem*
  "The host has 11 functions in include/bridge.h, and none reads a type or a component."
```

## 3. References

The research of 2026-12-10 holds each path below, in its rows D2, E3 and E7. Its folder is D:/Work/m42/research.

| Reference | Format | A change of a layout | The ids |
| --- | --- | --- | --- |
| flecs 4.2.0, `include/flecs/addons/json.h:40-55`, `:410-438` | JSON of the world, of an entity or of a value. The binary snapshot went in v4: `docs/MigrationGuide.md:504-505`. | Members by name. `strict` refuses an unknown member. | The reader remaps the anonymous ids: `src/addons/json/deserialize.c:121-165`. |
| Bevy 0.20, `crates/bevy_world_serialization/src/dynamic_world.rs:25-30`, `:92-123` | RON through reflection: `DynamicWorld`. | Fields by name, through the registry of types. | `write_to_world_with` maps each `Entity` through an `EntityHashMap`. |
| Unity Entities 1.5, `Unity.Entities/Serialization/SerializeUtility.cs:592`, `:670-690` | Binary images of the chunks, keyed by `StableTypeHash`. | None: an unknown hash throws, and a change of a layout needs a new bake. | `EntityRemapUtility` patches each `Entity` field after the load: `SerializeUtility.cs:250`. |
| EnTT 4.0.0, `src/entt/entity/snapshot.hpp:45-509` | No format: the user gives an archive. | The archive of the user. | `snapshot_loader` keeps the ids. `continuous_loader` maps the remote ids to local ids. |
| Unreal Mass 5.9 | None. | - | - |

What the references teach:

- A save that survives a change of a layout names each field. Unity names only the type, and a change breaks each save.
- A binary image is fast, and a text format is slow but survives a change. A format can be binary and still name its fields.
- Each one that loads into a running world remaps the ids, and only the fields that it knows to be ids.
- EnTT and flecs keep the ids for a full restore, and remap them for a part of a world.

## 4. The options

| Option | Pros | Cons |
| --- | --- | --- |
| A. No save in Bridge-Host: each game writes its own | No work here. | Each game writes the same code, and each one meets the change of a layout alone. |
| B. An image of the storage, as Unity | The fastest load: a copy. | A change of a field breaks each save. It also saves the free rows and the order of the tables. |
| C. A text format, as flecs and Bevy | A person reads it and merges it. | A parse of each number. A float needs 17 digits to come back the same. Larger. |
| D. A binary format that names each field, and a load by the rule of a reload | A copy for each field that did not change. It survives a change, by the rule that Bridge already applies. | It needs the description of each type in the save. |
| E. B and C, both | Each use gets its form. | Two formats, two readers, and two sets of cases. |

## 5. Overlap

- Bridge already matches the fields of a type that changed, at a hot reload. The load reuses that rule, and does not invent a second one.
- `describe` already gives the name, the offset, the count and the kind of each field. The save writes them, and needs no other schema.
- The inspector of Bridge-Host prints a value as text: `docs/decisions/inspector.md`. Thus the save needs no text format to show a save to a person.
- The snapshot of Bridge for the network restores a world in the same process, with the same layouts. It is no save: it does not survive a change.

## 6. The needs

| Need | A | B | C | D | E |
| --- | --- | --- | --- | --- | --- |
| Fast | Partly | Yes | No: a parse of each value | Yes: a copy for each unchanged type | Partly |
| Scalable | Partly | Yes | Partly | Yes: the cost grows with the saved rows | Partly |
| Future-proof | No | No: a change breaks it | Yes | Yes | Partly |
| Modular | Yes | Yes | Yes | Yes | Yes |
| Composable | No | Yes | Yes | Yes | Yes |
| Extensible | Yes | No | Yes | Yes: a new kind of field is a new item | Yes |
| Minimal | No: the same work in each game | Yes | Partly | Yes: one format | No: two formats |
| Explicit | Partly | No: the meaning of a byte is in the build | Yes | Yes: each field has its name | Yes |
| Portable | Partly | No: free rows and padding | Yes | Yes: little endian, fixed widths | Yes |
| Deterministic | Partly | No: the order of the tables is history | Partly: the round trip of a float | Yes: entities by id, types by name | Partly |
| Control | Yes | No | Partly | Yes | Partly |

## 7. Tailor

Option D is the base. The rows give the forks. Each one names the need that decides it.

| Fork | Decision | Need |
| --- | --- | --- |
| Binary or text | Binary only. A person reads a save through the inspector of a loaded world. | Fast, Minimal |
| The byte order | Little endian, with fixed widths. Each target of the project is little endian, and the part refuses to build on another. | Portable |
| The schema | Each saved type has its name, kind, storage layout, size and the fields of `describe`. A field of a nested struct is a field of its own, with its whole path, as the rule of a reload meets it. | Explicit |
| A type that did not change | Its fields and those of the world are the same: the load copies each value whole. | Fast |
| A type that changed | The rule of a reload: the fields by path, an added field at zero, a shorter array or a missing field a loss. A field of another kind refuses the load. | Future-proof, Explicit |
| The losses | The load takes a list of the losses that it accepts, as `losses` of a reload. A loss that is not in the list fails the load. So does a name of the list that it does not lose. | Explicit |
| A type that the world lacks | A loss of the whole type, by its name. With its name in the list, the load skips it. Else it fails. | Explicit |
| The order | The types by name. The entities by id. Thus 2 saves of one world are the same bytes. | Deterministic |
| The scope | The whole world, or a list of ids that the caller gives. | Control |
| A singleton | Saved with the world, on id 0, and never with a group. | Explicit |
| A toggle | The value and its bit, 1 byte after the place of the row. The load sets the bit with `set_on` of the target. Bridge has no write of the bit yet, so the target of the world refuses a row that is off. | Explicit |
| The width of an enum | Each field states the bytes of one item. Bridge lays an enum or a bitmask out in 1, 2 or 4 bytes. A load refuses another width. | Explicit |
| A tag | Its presence only: no bytes. | Minimal |
| A text | Its bytes in the save. The load writes them into the arena of the module that loads: `alloc` of that module. | Explicit |
| The ids at the load | 2 modes. `SAVE_KEEP_IDS` spawns each entity at its saved id, in a range of Bridge, and fails if the id is taken. `SAVE_NEW_IDS` spawns new ids, and remaps. Over Bridge, a spawn takes the id that Bridge gives: the target of the world refuses `SAVE_KEEP_IDS`. | Control |
| A reference | Only a field of the kinds keep, clear or cascade. The load maps its id to the new id. A plain `uint64_t` stays as it is. | Explicit |
| A reference out of the save | Loads as 0, for each kind. The result counts them. | Explicit |
| Who writes | The load writes as a module that the caller names, between 2 phases. Bridge checks the grants of that module, as for its own attach. | Modular |
| The lists | The target of the world queues the values, and writes `changes` of them in one list: one barrier for each list. | Fast |
| All or nothing | The load checks each type, each loss and the ids before its first write, so a fault of the save writes nothing. Bridge checks each list whole, and the lists before a refused one stay. | Explicit |
| The damage | The save ends with a hash of its bytes: FNV-1a of 64 bits. A load refuses a save whose hash differs. | Explicit |
| The version | A magic of 8 bytes and the number of the format. A load refuses a number that it does not know. Version 2 added the widths and the bits. Version 1 had no users, so no reader keeps it. | Future-proof, Minimal |
| The reads of Bridge | `save_world_open` reads each description and each row once, into a source. A nested struct becomes fields on their paths. | Modular, Explicit |
| The memory | The caller gives the buffer. `save_size` tells how many bytes the save needs. The part opens no file. | Control, Portable |

### The format

```text
header   : magic "BHSAVE\0\0", version U32, flags U32, types U32, entities U32, singletons U32, bytes U64
types    : for each type, by name: name, kind, storage, size, field count, then each field:
           path, type name, offset, count, kind, width
entities : each saved id, as U64, in the order of the ids
columns  : for each type: the count of rows, then each row: the place of its entity, the bit of a toggle,
           the value, the text bytes
end      : FNV-1a 64 of each byte before it
```

### What Bridge must give

The save reads a world through the host API of Bridge: `bridge_describe`, the tables, their columns and the cells.
`save_world_open` turns them into the types and the rows of a source.
`save_world_target` loads through `bridge_spawn`, `bridge_alloc` and `bridge_write`. The load needs 2 more things, and the main agent has the list:

- a write of the bit of a toggle;
- the kinds of a reference, for the remap.

## 8. Conclusion

Option D is chosen, as *7. Tailor* shapes it: one binary format that names each field, and a load by the rule of a reload.

| Option | Rejected because | It comes back if |
| --- | --- | --- |
| A | Each game writes the same code. | Never: the owner approved a save part. |
| B | A change of a field breaks each save. | A profile shows that the copy of each field costs more than a load of the same layout. Then the load of a type that did not change becomes one copy of a column. |
| C | A parse of each value, and two formats with the inspector. | A game needs saves that a person merges, as a source of content. That is a format of content, not a save. |
| E | Two formats, two readers. | The condition of C. |
