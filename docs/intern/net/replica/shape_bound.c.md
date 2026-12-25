# src/net/replica/shape_bound.c

This file bounds the memory, takes the shared rooms, and keeps the rings of states.

## The rings

A ring holds `baselines` kept states. A push writes over the oldest, and gives the room of its record.
A kept step of 0 is empty, since each step is from 1.

## Functions

| Function | Result |
| --- | --- |
| `shape_bound(bytes, s, clients, why)` | Refuses a count of bytes past `memory` of the shape, or past `NET_REPLICA_MEMORY_DEFAULT` when it is 0. A client gives 0 clients, and its line names none. |
| `shape_room(s, why)` | Takes the record of zeros, the datagram, the scratch record and the entry. Gives false, with the first missing one in `why`, when one is missing. |
| `ring_find(s, ring, step, k)` | Writes the room of the kept state of `step`, and gives false when the ring does not hold it. |
| `ring_push(s, ring, next, step)` | Keeps `step` in the room `next`, moves `next`, and gives the record to fill. |
| `ring_clear(s, ring, next)` | Empties the ring. |
