# src/net/replica/replica.h

This header gives the inner types and calls of the server and the client of replication.
It includes `replication.h`, for the varints, the reader and the deltas.

## The constants

| Constant | Content |
| --- | --- |
| `KIND_STATES`, `KIND_ACKS` | 1 and 2: the second byte of a datagram of states and of acks. |
| `ENTRY_STATE`, `ENTRY_GONE` | 1 and 2: the first byte of an entry of states. |
| `STATE_HEADER` | 12: the version, the kind, the count of 2 bytes and the step of 8 bytes. |
| `ACK_HEADER`, `ACK_ENTRY` | 4 and 16: the header of a datagram of acks, and one ack. |
| `SHOWN_NONE`, `SHOWN_MOVING`, `SHOWN_SETTLED` | 0, 1 and 2: the state of the shown record of a place. |
| `GONE_ENTRY` | 9: the kind and the id. Each entry starts with these bytes. |
| `RECEIVE_MOST` | 256: the most datagrams that one step or one pump reads. |

## The types

| Type | Content |
| --- | --- |
| `wide_t` | An integer of 128 bits, for a count of bytes that cannot overflow. |
| `kind_t` | One replicated type: its layout, its index in the world, and `at`, its first byte in a record. |
| `shape_t` | What the server and the client share: the calls, the types and the range. It also holds the bound of the memory, and the rooms of one datagram and one record. |
| `spot_t` | An entity of the server: its id, the step that last saw it, and the step that last changed it. |
| `seat_t` | An entity for one client of the server: see below. |
| `place_t` | An entity of the client: see below. |
| `take_t` | The state of one take: the reader, the step and id of the entry, and 3 flags. They tell whether the walk writes, whether the entry is old, and whether the take kept an entry. |
| `rows_t` | The columns of one table, while the server reads it. |

A record holds the value of each type, each at a multiple of 8 bytes. A kept state is the step of 8 bytes, then a record.

## seat_t

| Field | Content |
| --- | --- |
| `held` | The id that the client holds, or 0. |
| `acked` | The step of the state that the client acked, or 0. |
| `last` | The step of the last send, for the priority. |
| `left` | The step of the first end, or 0. While it is set, the server sends the end of `held`. |
| `newer` | How many kept states are newer than `acked`. At `baselines`, the server sends against zeros. |
| `next` | The next room of the ring. |

## place_t

| Field | Content |
| --- | --- |
| `id` | The id of the newest entry of the index. |
| `newest` | The step of that entry. An entry of an older or equal step is skipped. |
| `world` | The id that the world holds at the index, or 0. |
| `alive` | True when the newest entry is a state, and false after an end. |
| `dirty` | True when the next apply writes the index. |
| `ack` | True when the next pump acks the index. |
| `shown` | `SHOWN_NONE`: no shown record yet. `SHOWN_MOVING`: the shown record moves at each apply. `SHOWN_SETTLED`: it is the newest state. |

## The client

Besides the places, `struct net_client` holds these rooms and numbers.

| Field | Content |
| --- | --- |
| `saved` | A copy of the places, which a refused rollback puts back. |
| `blended` | With a blend, 2 records of each index: first the shown record, then the record that the next write gives the world. A taken write makes the second record the shown one. Null with no blend. |
| `blend` | The blend of the config: 0 writes the newest state. |
| `marks` | For each index, the take that last named it. With `checks`, the count of the takes, it finds an id twice in one datagram. It is scratch: no state reads it. |
| `stalls` | How many datagrams the window refused since the last take. |
| `late` | The step of the last datagram that the window refused. |
| `taken` | The newest step that the client took, from `start`. The window counts from it. |
| `top` | The newest step of a datagram that kept an entry since the last apply, or 0. |
| `at` | The step of the last apply. |
| `window` | The window of the steps. |
| `chained` | True in an apply with a chain: then each write names the newest state, with no blend. |
