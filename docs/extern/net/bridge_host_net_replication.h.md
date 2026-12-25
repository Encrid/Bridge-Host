# include/net/bridge_host_net_replication.h

This header gives the blocks of replication from a server. They quantize a float, encode the delta of one state, and schedule the sends.
They live in `net.a`, and need no call of Bridge. The server of replication joins them with the changed columns of Bridge.
Each block reads no clock, and gives the same result on each target.

## The model

The server keeps, for each client, the state that the client acked. For each entity that changed, it encodes a delta against that state.
The delta holds a mask of the fields that differ, then the value of each such field. The client decodes it onto the same acked state.
The schedule then orders the entities of a client by priority, and fills the datagrams of one step under a budget of bytes.

Relevancy and priority are the only filters. Each entity that a client sees has the `importance` of the server config, with no rate for each band of distance.
The server sends a delta for each changed entity, with no replicated array for each client.
No table maps the ids: *The ids*.

| Not used | Add it only if |
| --- | --- |
| A rate for each band of distance | A profile shows that far entities take the budget that near ones need. |
| A replicated array for each client, as Mass of Unreal sends | A host must speak the replication of Unreal to a server of Unreal. |
| A table that maps the ids of the server to ids of the client | Bridge stops giving ranges of ids. |

## NET_FIELDS_MOST

`NET_FIELDS_MOST`, 64, is the most fields of one layout. The mask of a delta has one bit for each field.

## NET_HELD

`NET_HELD` is the datagram of an entity that the budget of this step cannot hold. It waits for a later step, and its priority grows.

## NET_TOO_LARGE

`NET_TOO_LARGE` is the datagram of an entity whose delta and header pass `mtu`. The schedule never sends it.

## net_field_kind

`enum net_field_kind` tells how a field is sent.

| Value | Field | Sent as |
| --- | --- | --- |
| `NET_FIELD_BYTES`, 1 | Bytes of any count, such as a name. | The bytes of the new state. |
| `NET_FIELD_INT`, 2 | A signed or unsigned integer of 1, 2, 4 or 8 bytes. | The difference from the acked state, as a varint. |
| `NET_FIELD_FLOAT`, 3 | A float of 4 or 8 bytes. | The difference of the quantized values, as a varint. |

A varint holds 7 bits in each byte, the low bits first. Each byte but the last has its high bit set.
A difference is first zigzagged: 0 is 0, -1 is 1, 1 is 2, -2 is 3. A small change then costs 1 byte.

## net_blend

`enum net_blend` tells how the client blends a field, as *The blend* tells. It is the value of `net_field_t.blend`.

| Value | Field | Blend |
| --- | --- | --- |
| `NET_BLEND_NONE`, 0 | Any field. | None: the newest value. |
| `NET_BLEND_LINEAR`, 1 | A float, such as one axis of a position. | A straight mix. |
| `NET_BLEND_ANGLE`, 2 | A float that holds an angle in degrees. | A mix on the short arc, then a wrap into 0 to below 360. |
| `NET_BLEND_QUATERNION`, 3 | The first of 4 adjacent floats of one size: x, y, z and w. | A mix on the short way, then a normalize. |

## net_field_t

`net_field_t` tells one field of the state of an entity.

| Field | Content |
| --- | --- |
| `scale` | Only for `NET_FIELD_FLOAT`: the value times `scale` is the quantized value. It is above 0, and finite. |
| `offset` | The first byte of the field in the state. |
| `size` | The bytes of the field. |
| `kind` | A value of `enum net_field_kind`. |
| `blend` | A value of `enum net_blend`. 0: the client writes the newest value of the field. |
| `pad` | Unused. |

## net_layout_t

`net_layout_t` tells the state of one type of entity.

| Field | Content |
| --- | --- |
| `fields` | The fields, in the order of their `offset`, with no overlap. |
| `count` | The count of the fields, from 1 to `NET_FIELDS_MOST`. |
| `size` | The bytes of the state. Each field ends at most there. |

The states are in the order of the bytes of the machine. Each target of the part is little endian.

## net_candidate_t

`net_candidate_t` is one entity that the server can send to one client at this step.

| Field | Content |
| --- | --- |
| `id` | The id of the entity on the server. |
| `last_sent` | The step of the last send of this entity to this client, or 0. |
| `priority` | Set by `net_schedule`: `importance` times the steps since `last_sent`. |
| `importance` | The importance of the entity, from the host. The server gives one importance to each entity: `importance` of `net_server_config_t`. |
| `bytes` | The bytes of its delta. |
| `datagram` | Set by `net_schedule`: the number of the datagram, from 0, `NET_HELD` or `NET_TOO_LARGE`. |
| `pad` | Unused. |

## net_budget_t

`net_budget_t` holds the limits of the sends to one client at one step.

| Field | Content |
| --- | --- |
| `step` | The number of this step. |
| `budget` | The most bytes for this client at this step, with the headers. |
| `mtu` | The most bytes of one datagram, at most `NET_MTU_MOST`. |
| `header` | The bytes that each datagram spends before its first delta. It is below `mtu`. |
| `pad` | Unused. |

## net_quantize

`net_quantize` writes into `*q` the integer nearest to `value` times `scale`. A value halfway between 2 integers goes to the even one.
It gives 0, or `NET_REFUSED` when `scale` is not above 0. A product that is not a number, or past the range of 64 bits, is also refused. Then `*q` is 0.
The rounding uses only `floor`, `fmod` and exact operations, so each target gives the same integer.

## net_dequantize

`net_dequantize` gives `q` divided by `scale`.

## net_layout_check

`net_layout_check` gives 0 for a layout that the deltas can use. Else it gives `NET_REFUSED`, and writes the fault into `why`, which has `NET_WHY_MOST` bytes.
`net_delta_most`, `net_delta_encode` and `net_delta_decode` take only a layout that this check took.

| Fault | `why` |
| --- | --- |
| No field, or more than `NET_FIELDS_MOST`. | `count is <count>: from 1 to <most>` |
| A field of an unknown kind or of a size that its kind does not take. A float whose scale is not finite and above 0. | `field <index>: kind <kind> of <size> bytes, scale <scale>` |
| A field that starts before the end of the field before it, or ends past the size. | `field <index>: bytes <start> to <end>, out of order or past <size>` |
| A `blend` past `NET_BLEND_QUATERNION`, 1 or 2 on a field that is no float, or 3 with no 4 adjacent floats of one size. The 3 fields after a 3 have `blend` 0. | `field <index>: blend <blend>: 1 or 2 on a float, 3 on the first of 4 adjacent floats of one size, else 0` |

## net_delta_most

`net_delta_most` gives the most bytes of one delta of the layout. A varint takes at most 10 bytes, and a field of bytes takes its size.

## net_delta_encode

`net_delta_encode` compares `now` with `base`, the state that the client acked. It writes the delta into `out`, a room of `net_delta_most(l)` bytes.
It gives the bytes written, 0 when no field differs, or `NET_REFUSED` when a float of either state cannot be quantized.
2 floats differ only when their quantized values differ.

## net_delta_decode

`net_delta_decode` reads one delta from the `len` bytes at `bytes`, and applies it to `state`, which holds the acked state.
It gives the bytes of the delta that it read. The bytes after it stay unread, for the next record of the datagram.
A bad delta gives `NET_REFUSED`, and leaves `state` as it was:

- a mask of 0, or a mask that names a field past `count`;
- a delta that ends inside a varint or a field;
- a varint of more than 10 bytes, or past 64 bits;
- an acked float that cannot be quantized;
- a float of 4 bytes whose new value passes the largest float.

The decode reads no byte past `len`. It checks the whole delta first, then writes it.

## net_schedule

`net_schedule` orders the `count` candidates at `c`, and gives each one its datagram. Its result is the number sent, or `NET_REFUSED` for a bad budget.

1. The priority of each candidate is its `importance` times the steps since `last_sent`. The steps stop at the largest integer of 32 bits.
2. The candidates go by the highest priority first. Ties go by the smaller `id`, then by fewer `bytes`, a lower `importance`, and an earlier `last_sent`.
3. In that order, each candidate goes into the open datagram when its room and the budget hold it.
4. Else a new datagram opens, when the budget has room for one more header and this delta. Else the candidate gets `NET_HELD`, and the next one is tried.

The order is the same on each target, since each tie has a rule.

## The binding to a world

The server and the client join these blocks with a world, through `net_world_t`, and a transport of the host, through `net_transport_t`.
The server reads the columns of the replicated types, and sends to each client the entities that the client sees.
The client takes the datagrams, keeps the states of the server, and writes them into its world as a named module.
The host calls each function between 2 phases of its world, from one thread.

An entity is replicated when it holds each type of `types`, in a table. Its state is the values of those types, one after the other.
Each value starts at a multiple of 8 bytes in the state. The open refuses a type that is not in the tables.

## The ids

The server and the client share one range of entity indices: `first` to `first` plus `count` minus 1.
An entity of the server has the same id on the client, generation and all, so no table maps the ids. A reference in a value is the id of the server.

The deployment of the client gives this range to the host: a `bridge_range_t` with a null `module`.
So a spawn of a module of the client never takes an index of the range, and `bridge_spawn_at` makes the entity of the server there.
The server refuses its step when a replicated entity lies outside the range. The client refuses a datagram that names an id outside it.

## The baselines

The server keeps, for each client and entity, the state that the client acked, and the last `baselines` states that it sent.
It encodes a change against the acked state. The client keeps its last `baselines` states of each entity, so it holds that state too.

When the server sent `baselines` states since the ack, the client may have dropped the acked state. Then the server encodes against a state of zeros.
A lost datagram costs no wait. The server sends the newest state again at a later step, until the client acks it.

## The end of an entity

When an entity that a client holds stops being relevant to the client, or the server destroys it, the server sends its end.
It sends the end at each step, under the budget, until the client acks it. Then the entity may come again, whole.
A new entity at the index of an old one waits for the ack of the end of the old one. So the client never holds 2 entities at one index.

The client keeps the step of the end at its index, also for an id that it does not hold. Then it skips each later entry of an older step there.
Thus a state that comes late, after its end, makes no entity that the server no longer has.

## The memory

A step or a take needs no memory, since the open took it. The server holds, for each client and entity, a record of `baselines` plus 1 states.
Thus the memory of the server is about clients times entities times the state times `baselines`. The client holds `baselines` states for each entity, and its inputs.

The open counts each byte that it takes: the server or the client itself, each room, and the copy of `identity`. It counts each term in 128 bits.
A server or a client past its `memory` is refused at the open, with the bytes in `why`.

## The blend

The blend is the ruling of the owner: a blend of 2 states of the server in the part, as a setting, off by default. It smooths the view toward the newest state of the server.

With `blend` above 0, the client shows a smooth path to the newest state. The blend is for the view only: the newest state of the server stays the state of the client.
The client keeps a shown record for each entity. Each apply moves it from the shown value toward the newest state, and writes it. The `blend` of each field tells the move:

- 1, a position: `newest * (1 - blend) + shown * blend`. So at 0.25, the shown value keeps a quarter of its distance to the newest one.
- 2, an angle in degrees: the arc from the newest to the shown angle is wrapped into -180 to 180. So the move takes the short arc. The result is wrapped into 0 to below 360. So 1 and a shown 359 give 0 at 0.5. A float of 4 bytes that rounds up to 360 is written as 0.
- 3, a quaternion: when the dot product of the 2 quaternions is below 0, the shown one is flipped, since both give the same rotation. Then the mix of each part, and a normalize to unit length.
- 0: the newest value. A count or an id has no blend, so each integer and each field of bytes takes 0.

The mix is in doubles, in a form that stays finite for finite values. A float of 4 bytes is rounded once, at the write.

Each apply moves the shown record, also an apply with no new state. A field is near when it is within `0.5 / scale` of the newest value, half a step of its quantization.
The client writes the newest state exactly when each field of a blend of a type is near. It also does so when the mix leaves the stored bytes of each such field as they were.
A mix can stop short of the newest value: when its step is below half a step of the float.

The mix gives a quaternion of unit length. So a quaternion is near when each part is within `0.5 / scale` of the newest one scaled to length 1. Each quaternion is near a newest one of length 0.

The entity is then settled, and an apply with no new state writes it no more. So the host calls `net_client_apply` once a frame, and each moved entity comes to rest on the newest state.
The shown record moves only when the world takes the write. So a refused write and its retry move it once.

A straight mix of a rotation is wrong: the angles 359 and 1 mix to 180, and a mixed quaternion is not of unit length. So mark an angle 2 and a quaternion 3, never 1.
A blend above 0 with no field of a blend is refused at the open.

An entity with 1 state, such as a new one, writes that state. A blend needs 2 kept states, so it needs `baselines` from 2.

With a chain, the world holds the state that the steps run from. So an apply with a chain writes the newest state with no blend, also in a rollback and in each step that runs again. A predicting client smooths its view in the host.
The open counts 2 records of each entity against `memory`: the shown record, and the next one that a write names.

## The order of the steps

An entry whose step is not past the newest step at its index is old: a datagram came late. The client reads it whole, checks it, and skips it.
So a late datagram changes nothing, and the other entries of it are taken.

The client refuses a datagram whose step passes the newest step that it took by more than `window`. Before the first datagram, that step is `start`.
Each datagram that the client takes moves that step. So each forged datagram that is taken holds each index that it names, for up to `window` steps past the newest step.
A row of them moves further each time. Only the transport guards against it: it authenticates the server, and the client trusts what the server sends.

A client past the window refuses each datagram, after a long loss or with a wrong `start`. `net_client_get_stalls` tells the host so.

## The datagrams

Each datagram starts with the version and its kind. Each number is little endian, as each target is.

| Bytes | States, from the server | Acks, from the client |
| --- | --- | --- |
| 1 | `NET_REPLICA_VERSION`, 1 | `NET_REPLICA_VERSION`, 1 |
| 1 | 1, the kind of states | 2, the kind of acks |
| 2 | The count of the entries, from 1 | The count of the acks, from 1 |
| 8 | The step of the server, from 1 | Each ack: the id, then the step that the client took, 16 bytes |

An entry of states starts with its kind, 1 byte, and the id, 8 bytes. An end, of kind 2, holds nothing more.
A state, of kind 1, then holds the step of its base as a varint, 0 for zeros. A mask of the types follows as a varint, with a delta of each type in it.

The decode of a datagram is all or nothing. It checks each byte of the datagram first, and writes the states only when each check holds.
It reads no byte past the length. A refused datagram leaves the states of the client as they were. Only the scratch of the check moves: a count of the takes, and a mark of each index that it named.

## NET_REPLICA_VERSION

`NET_REPLICA_VERSION`, 1, is the first byte of each datagram of the replication. A datagram of another version is refused.

## NET_TYPES_MOST

`NET_TYPES_MOST`, 16, is the most types of one replication. The mask of an entry has one bit for each type.

## NET_BASELINES_MOST

`NET_BASELINES_MOST`, 32, is the most states that a server or a client keeps for one entity.

## NET_REPLICA_WINDOW_DEFAULT

`NET_REPLICA_WINDOW_DEFAULT`, 65536, is the window of a client whose `window` is 0: about 18 minutes of steps at 60 steps a second.

## NET_REPLICA_MEMORY_DEFAULT

`NET_REPLICA_MEMORY_DEFAULT`, 1 GiB, is the bound of the memory of a server or a client whose `memory` is 0.

## net_type_t

`net_type_t` names one replicated type.

| Field | Content |
| --- | --- |
| `name` | The name of the type in the world, with its namespace. |
| `layout` | The fields of the type. Its `size` is the size of the type. |

## net_replica_config_t

`net_replica_config_t` holds what the server and its clients share. Both must open with the same values.

| Field | Content |
| --- | --- |
| `types` | An array of `type_count` types. |
| `type_count` | From 1 to `NET_TYPES_MOST`. |
| `first` | The first index of the range, from 1. |
| `count` | How many indices the range holds, from 1. The range ends below the index `UINT32_MAX`. |
| `baselines` | How many sent states the server keeps, and taken states the client keeps, for each entity. From 1 to `NET_BASELINES_MOST`. |
| `mtu` | The most bytes of one datagram, at most `NET_MTU_MOST`. It holds the header and the largest entry. |
| `pad` | Unused. |

## net_server_config_t

`net_server_config_t` is the config of a server.

| Field | Content |
| --- | --- |
| `replica` | What the server shares with its clients. |
| `relevant` | Tells whether a client sees an entity: `relevant(ud, client, id)`. Null makes each entity relevant to each client. |
| `ud` | The first argument of `relevant`. |
| `memory` | The most bytes that the server takes. 0 is `NET_REPLICA_MEMORY_DEFAULT`. |
| `clients` | How many clients, from 1 to `NET_PEERS_MOST`. The transport numbers them from 0. |
| `budget` | The most bytes for each client and step. It holds the header and the largest entry. |
| `importance` | The importance of each entity, for the priority of the schedule. |
| `tables` | The most tables of the world: the room of `list_tables`. A world of more tables refuses the step. |
| `changes` | The room of `read_changes`. When the world lists more, the step reads each table again. |
| `pad` | Unused. |

## net_client_config_t

`net_client_config_t` is the config of a client.

| Field | Content |
| --- | --- |
| `replica` | What the client shares with its server. |
| `identity` | The identity of the module that the client writes as. It declares each type, and Bridge checks its grants. |
| `memory` | The most bytes that the client takes. 0 is `NET_REPLICA_MEMORY_DEFAULT`. |
| `start` | The step of the server when the client opens, as the host learns it when the client joins. 0 for a client that opens with the server. |
| `server` | The number of the server in the transport of the client. A datagram from another peer is dropped. |
| `input_bytes` | The bytes of one input of the host, for the prediction. 0 keeps no input. |
| `history` | How many steps of input the client keeps: 0 with no input, else from 1 to `NET_HISTORY_MOST`. |
| `window` | How many steps a datagram can pass the newest step that the client took. 0 is `NET_REPLICA_WINDOW_DEFAULT`. A loss of more steps stops the replication. |
| `blend` | The smoothing: from 0 to below 1. 0, the default, is off. *The blend* tells a value above 0. |

## net_datagram_t

`net_datagram_t` is one datagram that a host gives to a take.

| Field | Content |
| --- | --- |
| `at` | The first byte. |
| `len` | How many bytes. |

## net_server_open

`net_server_open` checks the config, the world and the transport, finds each type in the world, and takes the memory.
It gives null on a fault. Then `why`, of `NET_WHY_MOST` bytes, holds the reason:

- `the world or the transport lacks a call of the server`
- `clients is <n>: from 1 to 64`
- `tables is <n>, changes is <n> and importance is <n>: each from 1`
- `type_count is <n>: from 1 to 16, with types`
- `the range is <count> entities from index <first>: from index 1, and below index 4294967295`
- `baselines is <n>: from 1 to 32`
- `mtu is <n>: at most 65507`, or `mtu is <n>: the largest entry needs <n> bytes`
- `type <i>: it has no name`, or `type <i>: <fault of net_layout_check>`
- `type <i>, <name>: <fault>`, where the world cannot read its types, holds no such type, keeps it out of the tables, or gives another size
- `the types take more than 4294967295 bytes`: the record of an entity holds at most 32 bits of bytes
- `budget is <n>: the largest entry needs <n> bytes with its header`
- `memory: <clients> clients, <count> entities and a record of <n> bytes take <n> bytes, past <memory>`
- `no memory for <part>`: the first room that it could not take, such as `the server`, `the seats` or `the entry`

The server needs `read_tick`, `find_type`, `read_changes`, `list_tables` and `read_column` of the world.

## net_server_step

`net_server_step` runs one step of the server. The host calls it after the phases of its step, with the number of the step.
It gives 0. On a refusal it gives `NET_REFUSED`, and `why` holds the reason.

1. It takes each datagram of acks that waits in the transport, at most 256. A refused one is dropped and counted.
2. It reads the changes since the last step. It lists the tables that hold each replicated type, and copies the values of each changed table.
3. For each client, it finds each entity to send. That is a new one, a changed one, one that the client did not ack, and each end.
4. It encodes each entry, and `net_schedule` orders them under `budget` and `mtu`. Then it sends the datagrams of the step.

A refusal:

- `step <n>: it must come after step <n>`: the steps grow, from 1.
- `the transport failed`, or `client <n>: the transport failed`
- `the world cannot read`, or `table <n>: the world cannot read it`
- `the world holds <n> tables, past tables <n>`
- `table <n>: type <k> has a stride of <n>, and its layout states <n>`
- `table <n>: type <k> has <n> rows, and the table has <n>`
- `table <n>: type <k> is a toggle, which the replication does not send`: a type of the replication has a size, and a toggle has bits
- `entity <id>, index <n> and generation <n>: the range holds <count> entities from index <first>, of a generation from 1 to 4294967294`
- `entity <id>: a float of its state is not a number`

## net_server_take

`net_server_take` takes one datagram of acks from the client `client`. The step takes the acks of the transport with it.
A host calls it directly for a datagram that it reads itself. It gives 0, or `NET_REFUSED` when it drops the acks:

- `client <n>: from 0 to <n>`
- `the datagram of <n> bytes holds no acks of version 1`
- `the datagram holds <n> bytes for <n> acks`
- `ack <i>: id <id> is outside the range of <count> entities from index <first>`

An ack of a state that the server no longer keeps changes nothing. An ack of an end clears the entity for that client.

## net_server_get_counts

`net_server_get_counts` writes the counts of the server: the datagrams sent, the acks taken, the acks dropped, and the bytes sent.

## net_server_close

`net_server_close` frees the server. It takes null.

## net_client_open

`net_client_open` checks the config, the world and the transport, finds each type in the world, and takes the memory.
It gives null when the open fails. The faults of the shared config are those of `net_server_open`, and also:

- `the world or the transport lacks a call of the client`
- `the client names no module`
- `input_bytes is <n> and history is <n>: both 0, or history from 1 to 4096`
- `blend is <x>: from 0 to below 1`: a negative value, 1 or more, or not a number. The open does not clamp it.
- `blend is <x> and baselines is <n>: a blend needs 2 baselines`
- `blend is <x> and no field has a blend: mark the positions and the rotations`
- `memory: <count> entities and a record of <n> bytes take <n> bytes, past <memory>`
- `the states of <n> entities with <n> types are more than 4294967295 edits`: the client writes the states of all entities in 1 call
- `no memory for <part>`, the first missing room of the client, such as `the client`, `the places` or `the blended records`

The client needs `find_type`, `spawn_at` and `write` of the world, and `run` for a rollback.

## net_client_take

`net_client_take` takes one datagram of states. It keeps the states, and writes nothing into the world: `net_client_apply` does.
It gives 0, or `NET_REFUSED` when it drops the datagram. A refused datagram leaves the client as it was:

- `the datagram holds <n> bytes: a header needs 12`
- `version <n>: this part reads version 1`
- `kind <n>: a client takes states, of kind 1`
- `the datagram holds <n> entries of step <n>: each from 1`
- `step <n> is past step <n> by more than the window of <n> steps`
- `the datagram holds <n> bytes past its <n> entries`
- `entry <i>: it ends past the datagram`, or `entry <i>: it ends inside a varint`
- `entry <i>: id <id> is outside the range of <count> entities from index <first>`
- `entry <i>: id <id> comes twice`
- `entry <i>: id <id>, while the client holds id <id>`
- `entry <i>: kind <n> is no kind of entry`
- `entry <i>: mask <n> names a type past type <n>`
- `entry <i>: base step <n> is not before step <n>`
- `entry <i>: no state of step <n> to decode against`
- `entry <i>: type <k> holds a bad delta`

The client trusts the states of a datagram that it takes. So the transport authenticates the server, as it does for the lockstep.

## net_client_pump

`net_client_pump` takes each datagram that waits in the transport, at most 256, then sends the acks of each entity that it took.
A datagram from a peer other than `server` is dropped and counted. It gives 0, or `NET_REFUSED` when the transport failed.

## net_client_input

`net_client_input` keeps the input of the host for a step, `input_bytes` bytes, for a rollback. It gives `NET_REFUSED` with no `input_bytes`.

## net_client_apply

`net_client_apply` writes into the world each state that the client took since the last apply. `now` is the last step that the client ran.
It destroys each entity that ended, spawns each new one at the id of the server, then attaches each value, as the module `identity`.
It gives 0. When the world or the chain refuses, it gives `NET_REFUSED`, and `why` tells the cause.

With no `chain`, it writes at once. With `blend` above 0, it also moves each entity that is not settled, as *The blend* tells. With a chain, it predicts. It restores the step of the newest state, writes, then runs each later step again.

Only a datagram with an entry that the client kept moves that step. So a datagram of old entries only runs nothing again.
The restored step is past the step of the last apply. So the image that it restores holds the writes of that apply.

When that step is not before `now`, it writes at once. Each step that runs again takes its input, and the chain keeps it again.

A refused apply keeps each state that the world did not take, and the next apply writes it again. A write counts only once the world took it.
A refused rollback puts the client back as it was before it, so the next apply restores the same step again.
Until then, the world may be at the restored step. The host calls apply again before it runs its next step, or closes the client.

A refusal:

- `the world refused the despawns`, `the world refused the spawns`, or `the world refused the states`
- `the world lacks run, which a rollback needs`
- `the chain cannot restore step <n>`
- `step <n>: its input is gone`
- `step <n>: the run again failed`

## net_client_get_stalls

`net_client_get_stalls` gives how many datagrams the client refused for the window since it last took one. 0 is no stall.
Else it writes into `why` the step of the last such datagram, the newest step that the client took, and the window:

- `<n> datagrams past the window since the last take: step <n> is past step <n> by more than <n> steps`

A host that sees a stall that lasts opens the client again, with the step of the server as `start`.

## net_client_get_counts

`net_client_get_counts` writes the counts of the client: the datagrams of acks sent, the datagrams taken, the datagrams dropped, and the bytes sent.

## net_client_close

`net_client_close` frees the client. It takes null.
