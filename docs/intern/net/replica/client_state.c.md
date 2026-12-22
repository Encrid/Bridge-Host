# src/net/replica/client_state.c

This file reads one state of a datagram.

## The base

A base step of 0 is zeros. Else the ring of the same live id must keep that step.
The deltas apply to a copy of the base in the scratch record. The second walk keeps it in the ring.

## Functions

| Function | Result |
| --- | --- |
| `find_base(c, k, base)` | Gives the record of the base step, or null. |
| `take_deltas(c, k, mask)` | Decodes the delta of each type of the mask. |
| `keep_state(c, k)` | Keeps the state, and marks the place to write and to ack. A new id empties the ring and drops the shown record first. |
| `take_varints(c, k, base, mask)` | Reads the base step and the mask, and checks both. |
| `client_state(c, k)` | Reads one state. |
