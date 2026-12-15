# src/net/replica/client_entry.c

This file reads one entry of a datagram of states.

## The order

An entry must be newer than the newest entry of its index. So an old datagram that comes late changes nothing.
A state of a new id at an index that holds another live id is refused: the server sends the end first.

## Functions

| Function | Result |
| --- | --- |
| `client_refuse(k, fault, ...)` | Writes the line with the number of the entry, and gives `NET_REFUSED`. |
| `check_place(c, k)` | Refuses an id twice, an old step, or a second live id at the index. |
| `take_gone(c, k)` | Keeps an end: it empties the ring, and sets `dirty` and `ack`. |
| `client_entry(c, k)` | Reads the kind and the id, and takes the entry. |
| `client_ring(c, slot)` | Gives the ring of a place. |
