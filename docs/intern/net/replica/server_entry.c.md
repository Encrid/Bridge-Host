# src/net/replica/server_entry.c

This file encodes the entry of one entity for one client.

## The base

The base is the acked state while the ring holds it. Else it is zeros, and the base step is 0.
The deltas are first written past the room of the 2 varints, then moved after them.

## Functions

| Function | Result |
| --- | --- |
| `server_seat(s, client, slot)` | Gives the seat of an entity for a client. |
| `server_ring(s, client, slot)` | Gives the ring of the states sent to a client. |
| `put_deltas(s, from, now, out)` | Encodes a delta of each type, and gives the mask in the high 32 bits and the bytes in the low ones. |
| `put_state(s, client, slot, out)` | Writes the base step, the mask and the deltas. |
| `server_entry(s, client, slot, out)` | Writes an end, or a state, and gives its bytes. |
