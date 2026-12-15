# src/net/replica/client_entry.c

This file reads one entry of a datagram of states.

## The order

An entry that is not newer than the newest entry of its index is old: the walk reads it and skips it. So a datagram that comes late changes nothing.
An end raises the newest step of its index, also for an id that the client does not hold. So a state that comes after its end makes no entity.
A state of a new id at an index that holds another live id is refused: the server sends the end first.

## Functions

| Function | Result |
| --- | --- |
| `client_refuse(k, fault, ...)` | Writes the line with the number of the entry, and gives `NET_REFUSED`. |
| `check_place(c, k)` | Refuses an id twice, and a second live id at the index. It tells whether the entry is old. |
| `take_gone(c, k)` | Keeps an end that is not old: it empties the ring, and sets `dirty` and `ack`. |
| `client_entry(c, k)` | Reads the kind and the id, and takes, skips or refuses the entry. |
| `client_ring(c, slot)` | Gives the ring of a place. |
