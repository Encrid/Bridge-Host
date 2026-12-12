# src/save/save_carry.c

This file meets each saved type with the world, and learns its losses from the relay before the first write.

## Functions

| Function | Result |
| --- | --- |
| `find_world(l, t)` | Finds the type in the world, and reads its size and storage. An absent type, or a toggle off that the world does not keep as one, is a loss by its name. |
| `probe(l, t)` | Relays a zero value of the type, with room for 239 bytes of losses. Refuses a relay that refuses, and losses past the room. Takes each loss that it names. |
| `save_find(l)` | Finds each type with rows, then counts the references of each found type, for the room of the load. |
| `save_carry(l)` | Probes each found type with rows, then checks that each name of the list was used. |

A type with no row is never relayed, so it makes no loss.
