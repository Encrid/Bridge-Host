# src/net/replication/replication.h

This header gives the inner calls and types of replication.
It states with `static_assert` that the target is little endian. The fields of a state are read with `memcpy`, and need that order.

## The types

| Type | Content |
| --- | --- |
| `reader_t` | The bytes of a delta: `at`, their count `len`, and `used`, the bytes read so far. |
| `fill_t` | The state of a schedule. `spent` is the bytes of the budget used, and `room` the bytes left in the open datagram. `datagrams` counts the datagrams. |

## The constants

| Constant | Content |
| --- | --- |
| `VARINT_MOST` | 10: the most bytes of a varint of 64 bits. |
