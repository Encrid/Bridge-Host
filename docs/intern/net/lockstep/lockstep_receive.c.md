# src/net/lockstep/lockstep_receive.c

This file takes one datagram, whole or not at all.

## 2 reads

`lockstep_receive` reads the datagram 2 times with `read_all`.
The first read only checks each byte. When it finds a fault, the datagram counts as dropped, and nothing changes.
The second read takes the acks and the records. Thus a datagram with a fault at its end changes no stream.

## Functions

| Function | Result |
| --- | --- |
| `read_head(l, r)` | Checks the head and the sender. |
| `take_ack(l, r, origin, stream)` | Takes one ack, when it is above the last ack and not above the records of this peer. |
| `read_acks(l, r)` | Reads the acks of each stream that this peer sends to the sender. |
| `read_all(l, r)` | Reads the whole datagram. Gives false for a fault. |
| `lockstep_receive(l, from, bytes, len)` | Takes the datagram, or drops it. |
