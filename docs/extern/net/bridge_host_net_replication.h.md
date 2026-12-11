# include/net/bridge_host_net_replication.h

This header gives the blocks of replication from a server. They quantize a float, encode the delta of one state, and schedule the sends.
They live in `net.a`, and need no call of Bridge. The server of replication joins them with the changed columns of Bridge.
Each block reads no clock, and gives the same result on each target.

## The model

The server keeps, for each client, the state that the client acked. For each entity that changed, it encodes a delta against that state.
The delta holds a mask of the fields that differ, then the value of each such field. The client decodes it onto the same acked state.
The schedule then orders the entities of a client by priority, and fills the datagrams of one step under a budget of bytes.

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

## net_field_t

`net_field_t` tells one field of the state of an entity.

| Field | Content |
| --- | --- |
| `scale` | Only for `NET_FIELD_FLOAT`: the value times `scale` is the quantized value. It is above 0, and finite. |
| `offset` | The first byte of the field in the state. |
| `size` | The bytes of the field. |
| `kind` | A value of `enum net_field_kind`. |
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
| `importance` | The importance of the type of the entity, from the host. |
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
