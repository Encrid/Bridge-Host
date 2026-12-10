# src/net/lockstep/lockstep.h

This header gives the state of a lockstep, its streams, and the constants of its datagram.

## The streams

Each peer holds 2 streams for each peer, itself too: `LOCKSTEP_INPUTS` and `LOCKSTEP_SUMS`.
A stream is a ring of records. `have` counts each record that the stream ever took, so record `k` sits at slot `k % slots`.
A record leaves the ring only when each reader is past it: `docs/intern/net/lockstep/lockstep_stream.c.md`.

| Field of `lockstep_stream_t` | Content |
| --- | --- |
| `records` | The ring, `slots * size` bytes. |
| `have` | The count of the records that the stream took. |
| `size` | The bytes of one record. |
| `slots` | The records that the ring holds. |
| `pad` | Unused. |

## The acks

`acked` holds, for each peer `d`, each peer `o` and each stream, how many records of `o` the peer `d` acked.
Only the streams that this peer sends to `d` use it.

## struct net_lockstep

| Field | Content |
| --- | --- |
| `c`, `t` | The copies of the config and of the transport. |
| `ran` | The count of the steps that ran. |
| `rounds` | The count of the pumps. It turns the first peer of each datagram. |
| `desynced` | True after a desync. |
| `desync` | The desync. |
| `counts` | The counts of the datagrams. |
| `streams` | The streams: `peers * LOCKSTEP_STREAMS`, by peer, then by stream. |
| `acked` | The acks: `peers * peers * LOCKSTEP_STREAMS`. |
| `datagram` | The room of one datagram, `mtu` bytes, for a receive and for a send. |

## lockstep_cursor_t

| Field | Content |
| --- | --- |
| `bytes`, `len` | The datagram. |
| `at` | The place of the next byte to read. |
| `from` | The sender that the transport gave. |
| `apply` | False on the first read, which only checks. True on the second, which writes. |

## The constants

| Constant | Value |
| --- | --- |
| `LOCKSTEP_MAGIC`, `LOCKSTEP_VERSION`, `LOCKSTEP_KIND` | The first 4 bytes of a datagram. |
| `LOCKSTEP_HEAD` | 8: the bytes of the head. |
| `LOCKSTEP_ACK` | 8: the bytes of the acks of one peer. |
| `LOCKSTEP_BLOCKS` | 2: the bytes of the count of the blocks. |
| `LOCKSTEP_BLOCK` | 10: the bytes of the head of a block. |
| `LOCKSTEP_SUM` | 8: the bytes of a sum. |
| `LOCKSTEP_RECEIVE_MOST` | 256: the most datagrams of one pump. |
