# src/net/lockstep/lockstep_block.c

This file reads one block of a datagram.

## The checks

A block must name a peer and a stream, and the sender must send that stream to this peer: `lockstep_is_forwarded`.
Its records must fit before the end of the datagram.
On the second read, each record whose index is `have` goes into the stream. A record before it is a copy, and a record after a gap waits for a later datagram.

## Functions

| Function | Result |
| --- | --- |
| `read_records(l, r, which, count)` | Checks the size of the records, and takes them on the second read. |
| `lockstep_read_block(l, r)` | Reads one block. Gives false for a fault. |
