# The net

The question: how do 2 machines or more share one world of Bridge, by lockstep or by a server that owns the state?
State: decided on 2026-12-10. The owner approved a net part with both models, and ruled on the topology, the smoothing and the rollback. *8. Conclusion* gives the choice and the forks.

## 0. Where it sits

A game with more than one player runs its world on more than one machine, and each machine must show the same state.
Bridge gives no net: research row A7 of Bridge. It gives a deterministic run, which lockstep needs: the need Deterministic of Bridge.
Each host of Bridge that runs a game for more than one player needs this, so it belongs to Bridge-Host.
A solution gives a host 2 models: lockstep for a game whose run is deterministic, and replication from a server for each other game.
It matters now, since Bridge adds a snapshot, a restore, a checksum, the changed columns and the ranges of ids for it.

## 1. The problem

- Each host has its own sockets: Unreal has its own, and a test has none. The net cannot own the transport.
- A lockstep step needs the inputs of each player before it runs, and a check that each machine got the same state.
- A server cannot send each value at each tick: the bandwidth is finite, and many values do not change.
- An id of the server is not an id of the client, and a reference in a value must name the same entity on both.
- A client that waits for the server feels the latency. A client that predicts must correct its state when the server answers.

## 2. What is written

The place of each quote comes first.

```text
Bridge docs/contributing/needs.md, *The needs*
  "The same inputs, settings and calls give the same results in the same order, on each run, each machine and each platform."
docs/contributing/needs.md, *The needs*
  "A measure of time is no result."
Bridge research of 2026-12-10, Bridge row E3
  "Each module holds a block of spawns ids reserved at each barrier. No fixed ranges, no remote/networked id space."
```

## 3. References

The paths below come from the rows A7, E3 and A5 of the research of 2026-12-10.

| Reference | Model | Deltas | Bandwidth | Ids | Prediction |
| --- | --- | --- | --- | --- | --- |
| Unity Netcode for Entities 1.14.4, Documentation~/ghost-snapshots.md:11-23, :132-138 | Server owns the state: ghosts | A change mask and a delta for each field, against the last snapshot that the client acked | A queue by importance, under a snapshot of one MTU; `MaxSendRate`; relevancy | `GhostInstance.ghostId` of the server, mapped to a local entity | `PredictedSimulationSystemGroup`: a rollback and a run again |
| Unity, Runtime/Authoring/GhostFieldAttribute.cs:14-40 | - | `Quantization`: a float times a scale, sent as an integer | - | - | - |
| Unreal Mass 5.9, MassReplication | Server to client, experimental | FastArray of the bubble of each client | A LOD of replication for each viewer | `FMassNetworkID` | None |
| flecs 4.2.0, docs/EntitiesComponents.md:411-456, :498-545 | Blocks only | - | - | `ecs_entity_range_set`, `ecs_make_alive`: the same id on each machine | - |
| EnTT 4.0.0, docs/md/entity.md:1181-1234 | Blocks only | - | - | `continuous_loader` maps a remote id to a local id | - |
| Bevy 0.20 | None | - | - | `spawn_at` | - |

What the references teach:

- The server model sends a change against the state that the client acked, and never a full state at each tick.
- Unity bounds each snapshot to one MTU, and sends the most important entities first. The others wait, and gain importance.
- A quantized float costs a few bits, and the server and the client round it the same way.
- flecs gives the same id on each machine with a range, so no table maps the ids. EnTT and Unity keep a table.
- None of them ships lockstep. A lockstep game is deterministic, and sends only its inputs and a check.

## 4. The options

| Option | Pros | Cons | In the end |
| --- | --- | --- | --- |
| A. No net in Bridge-Host | No work here. | Each game writes both models again. | Each game writes lockstep or replication itself. |
| B. Lockstep only | Small: inputs and a checksum. | A game whose run is not deterministic, or with many players, cannot use it. | Net only for a game that is deterministic and has few players. |
| C. Replication only | Each game can use it. | A game of many units sends each unit, where lockstep sends only the inputs. | Net for each game, at the cost of each unit on the wire. |
| D. Both models in one part, over one pluggable transport | Each game takes its model. The 2 models share the transport, the stream of inputs and the framing. | The largest part. | Each game takes its model, and both models share one transport. |
| E. Both models in 2 parts | Each part is smaller. | The transport, the inputs and the framing are in 2 places, or in a third part. | The models of D, with their shared code in 2 parts. |

## 5. Overlap

- The snapshot, the restore, the checksum and the changed columns of Bridge are the blocks. The part uses them, and computes none again.
- The description of a type gives the fields for the diff of each field. The save and the inspector read the same description: `docs/decisions/save.md`.
- The stream of inputs is one stream: lockstep sends it to each peer, and a client of the server sends it to the server.

## 6. The needs

| Need | A | B | C | D | E |
| --- | --- | --- | --- | --- | --- |
| Fast | Partly | Yes | Yes | Yes: a diff only of the changed columns | Yes |
| Scalable | Partly | Partly: players stay few | Yes: a budget, not the world | Yes | Yes |
| Future-proof | No | Partly | Partly | Yes | Yes |
| Modular | Yes | Yes | Yes | Yes: the host gives the transport | Yes |
| Composable | No | Partly | Partly | Yes | Yes |
| Extensible | Yes | No | No | Yes | Yes |
| Minimal | No | Yes | Yes | Yes: one transport, one stream of inputs | No: shared code in 2 parts |
| Explicit | Partly | Yes | Yes | Yes: a desync names its step | Yes |
| Portable | Partly | Yes | Yes | Yes | Yes |
| Deterministic | Partly | Yes | Yes | Yes: no time in a result | Yes |
| Control | Yes | Yes | Yes | Yes | Yes |

## 7. Tailor

Option D is the base. Each row states a fork, what the part does, and the need that chose it.

| Fork | Decision | Need |
| --- | --- | --- |
| The transport | A table of 2 calls that the host gives: `send` a datagram to a peer, and `receive` one. A datagram can get lost, come twice or come late. | Modular |
| The test transport | `net_udp`, on the loopback. A host such as Unreal gives its own. | Portable |
| The size of a datagram | A setting, `mtu`, 1200 bytes by default. | Control |
| The time | The host calls the part with the number of its step. The part reads no clock. | Deterministic |
| The inputs | The host gives the bytes of its input for a step. `input_bytes` is a setting. Each datagram repeats each input that the peer did not ack, so a lost datagram costs no wait. | Fast, Explicit |
| Lockstep: the step | The part gives the inputs of step `n` once it holds the input of each peer for `n`. The host writes them into the world, and runs its phases. | Modular |
| Lockstep: the delay | A setting, `input_delay`, in steps: an input of step `n` applies at step `n + input_delay`. | Control |
| Lockstep: the memory | A setting, `window`: how many steps of input each peer holds, for each other peer. The open takes all the memory, and a step takes none. | Control, Fast |
| Lockstep: the peers | 2 ways, by the setting `topology`. `NET_MESH`, the default, sends from each peer to each other peer. `NET_RELAY` sends through one peer, for peers that cannot reach each other and for more peers. `peers` is a setting, and the set of peers is fixed for a game. | Control |
| Lockstep: the check | The host gives the checksum of Bridge after each step. Each `check_every` steps, the peers send it. 2 different sums give `NET_DESYNC`, with the step and both sums. | Explicit |
| Lockstep: after a desync | Lockstep stops, and each call answers the desync. The host decides what comes next. | Explicit |
| Replication: what is sent | The types that the host names, each with a rule for each field. A type or a field that no rule names is not sent. | Explicit |
| Replication: the delta | Only the changed columns of Bridge. For each one, a mask of the fields that differ from the state that the client acked. | Fast |
| Replication: a quantized field | A rule of a float field gives a scale. The server sends the rounded integer, and the client divides. The rounding is to the nearest, ties to even. | Deterministic |
| Replication: relevancy | The host gives, for each client, the ids that the client sees. The part sends no other. | Modular |
| Replication: priority | For each entity and client: the importance of its type, times the steps since its last send. The highest go first. Ties go by the smaller id. | Scalable, Deterministic |
| Replication: the budget | `budget`: the bytes for each client and step. A datagram holds at most `mtu`. What does not fit waits for a later step, and a smaller entity after it in the order goes first. Thus the budget is not left unused. A delta larger than a datagram is never sent, and the schedule names it. | Control, Scalable |
| Replication: the layout | The host gives the fields of each type: offset, size, kind and scale. The fields are in order, with no overlap, at most 64. The description of a type in Bridge fills it. | Explicit |
| Replication: a number in a delta | The difference from the acked value, zigzagged, as a varint. A small change costs 1 byte. A field of bytes is sent whole. | Fast |
| Replication: a bad delta | The decode checks the whole delta, then writes it: all or nothing. | Explicit |
| Replication: the ids | The server ids live on the client at the same id, in a range of Bridge that the spawns of the client do not use. No table maps them. | Minimal |
| The ranges in the deployment | `[ranges]`, a table keyed by the module, with `host` for a range of the host. The host sorts the ranges by `first`, so the order of the files does not move an index. | Explicit, Deterministic |
| Replication: a reference | Sent as the id of the server. It needs no map, since the id is the same on the client. | Minimal |
| Replication: the writes of the client | The part writes as a module that the host names. Bridge checks its grants. | Modular |
| Replication: the baselines | The server keeps the last `baselines` sent states of each entity for each client, and the client keeps its last `baselines` states. A delta goes against the acked state, or against zeros when the client may have dropped it. A lost datagram costs no wait. | Fast, Explicit |
| Replication: the end of an entity | A destroyed entity, or one that a client stops seeing, gets an end, sent until the client acks it. Then the client destroys it. A new entity at that index waits for the ack, so the client never holds 2 at one index. The step of each end blocks older entries at its index, even when the client never held that id. Without it, a reordered datagram could bring a state after its end, and that entity would stay for good. The cost: a forged end that is taken holds its index for up to `window` steps. | Explicit |
| Replication: the memory | The open takes all the memory, counted in 128 bits: clients times entities times a record times `baselines`, for the server. The bound is a setting, `memory`, of 1 GiB by default. Past it, the open refuses with the bytes. A step takes none. | Control, Fast |
| Replication: the format | Version 1. A datagram of states holds entries of a state or an end. A datagram of acks holds an id and a step for each entity. The decode checks the whole datagram, then keeps it: all or nothing. | Explicit |
| Replication: the order of the steps | An entry not newer than its index is old, and skipped: a late datagram changes nothing. A datagram past the newest taken step by more than `window`, a setting of 65536 steps by default, is refused. The window bounds one forged datagram, not a series: each one that is taken moves the newest step. So the authentication of the transport is the guard. A client past the window tells the host by `net_client_get_stalls`. | Explicit, Control |
| Replication: a refused write | The client keeps a write only after the world took it, and the next apply writes the rest again. A refused rollback puts the client back, and the next apply restores the same step. | Explicit |
| Replication: the trust | The client takes the steps and the ids of a datagram as the server gave them. So the transport of the host authenticates the server. The part bounds each read, and refuses an id outside the range. | Explicit |
| Prediction | One way: a rollback of the whole world. The client keeps its inputs, and a snapshot for each of the last `history` steps. A state of the server for step `t` restores the world of `t`, writes the state, and runs each step after `t` again. | Explicit |
| The images | Bridge gives the mechanism: a full image, a delta image since a stated barrier, and the apply of one image, all or nothing. Each image is sized by a query, into a buffer of the caller. | Modular, Minimal |
| The chain | The part keeps it: a full image every `keyframe` steps, and a delta image for each step between them. A full copy at each step grows with the world, not with the work. | Scalable, Fast |
| A restore to step `t` | The part applies the newest full image at or before `t`, then each delta image after it up to `t`, in order. | Explicit |
| The memory of the rollback | The full images and the delta images of the last `history` steps. The part tells the bytes of each image, and a case measures them. | Explicit |
| Smoothing | None in the part: the client writes the newest state of the server. A module of the game can smooth by itself. | Minimal |
| A bad datagram | The part drops it and counts it. It reads no byte past the end. | Explicit |

### What Bridge must give

Bridge now gives these calls, which the net part needs to read and write a world:

- the reads of the storage: `bridge_count_types`, `bridge_describe`, `bridge_list_tables` and `bridge_read_column`;
- a write as a module: `bridge_write`;
- a range of ids: `bridge_spawn_in` for the entities that a client makes, and `bridge_spawn_at` for the ids that the server gives;
- since Bridge v0.18.0, the tick and the changed read: `bridge_read_tick` and `bridge_read_changes`;
- since Bridge v0.18.0, the images: `bridge_take_image`, `bridge_take_delta`, `bridge_checksum`, `bridge_apply_image` and `bridge_seed_image`.

The chain and the replication bind these calls through `net_world_t` of `bridge_host_net_world.h`. Thus `net.a` needs no link with Bridge.

The sockets of `net_udp` come from mosl v0.9.0, in the archive `net_udp.a`. Thus `net.a` stays free of mosl.
Lockstep needs only the checksum, which the host gives as a number: the `sum` of a link of the chain.
Thus the quantize, the delta, the schedule and the replication are in `net.a`.

## 8. Conclusion

Option D is chosen, as *7. Tailor* shapes it: one part with lockstep and replication, over a transport of the host.

The world binding of replication writes the states into a world of Bridge, as a module. It reads the changed columns with `bridge_read_changes`, and keeps its rollback in the chain.
It uses `bridge_spawn_at` for the ids that the server gives. A range of the host keeps the spawns of each module of the client out of those ids.

### The rulings of the owner

| Point | Ruling | The choice that it rejects |
| --- | --- | --- |
| The topology of lockstep | Both, by a setting: a mesh by default, and a relay through one peer. | A mesh only. |
| Smoothing | A blend of 2 states of the server in the part, as a setting, off by default. | No smoothing in the part. |
| The rollback | A rollback of the whole world, from images of the changed columns only. The part keeps the chain, and Bridge applies one image. | A full copy at each step, a rollback of the predicted entities only, and a chain in Bridge. |

| Option | Rejected because | It comes back if |
| --- | --- | --- |
| A | Each game writes both models. | Never: the owner approved a net part. |
| B | A game that is not deterministic cannot use it. | Never: D holds it. |
| C | A game of many units sends each unit. | Never: D holds it. |
| E | The shared code sits in 2 parts. | The 2 models stop sharing the transport or the stream of inputs. |

### The behaviors of the references

| Reference | What it does | Here | It comes back if |
| --- | --- | --- | --- |
| Unity Netcode | The server owns the state: ghosts | In: replication. | - |
| Unity Netcode | A change mask and a delta for each field, against the last snapshot that the client acked | In: *7. Tailor*, the row of the delta. | - |
| Unity Netcode | A queue by importance, under a snapshot of one MTU | In: *7. Tailor*, the rows of the priority and of `mtu`. | - |
| Unity Netcode | `MaxSendRate` | In: `budget`, the bytes for each client and step. | - |
| Unity Netcode | Relevancy | In: the host gives the ids that each client sees. | - |
| Unity Netcode | `GhostInstance.ghostId` of the server, mapped to a local entity | Out: the client keeps the id of the server, in a range of Bridge, so no table maps the ids. | Bridge stops giving ranges of ids. Then the part keeps a table, as Unity does. |
| Unity Netcode | `PredictedSimulationSystemGroup`: a rollback and a run again | In: *7. Tailor*, the row of the prediction, for the whole world. | - |
| Mass | Server to client, experimental | In: replication, from the server to each client. | - |
| Mass | A FastArray of the bubble of each client | Out: the part sends the deltas of the changed columns, with no array for each client. | A host must speak the replication of Unreal to a server of Unreal. |
| Mass | A LOD of replication for each viewer | Out: relevancy and priority only. Each entity that a client sees gets the rule of its type. | A profile shows that far entities take the budget that near ones need. Then a rule gives a rate for each band of distance that the host gives. |
| Mass | `FMassNetworkID` | Out: the id of Bridge is the id on the wire. | The condition of the id of Unity. |

### The ranges of the deployment

| Form | Rejected because |
| --- | --- |
| `[[ranges]]`, a list of ranges | The TOML reader takes no array of tables, and the list needs new rules to merge the presets. A keyed table gets one range for each module, and the merge of any other key. |
