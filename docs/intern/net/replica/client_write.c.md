# src/net/replica/client_write.c

This file writes the places into the world.

## The order

The writes go in 3 calls: the destroys, then the spawns at the ids of the server, then the attaches.
So a spawn finds its index free when the old entity there ended. The attaches name the newest state of each ring.

## A refusal

A refused call stops the apply. The client and the world may then differ, so the host closes both.

## Functions

| Function | Result |
| --- | --- |
| `put_ends(c)` | Writes a destroy of each entity that the world holds and the place no longer does. |
| `put_spawns(c)` | Lists the id of each live place that the world does not hold. |
| `put_one(c, i, n)` | Writes an attach of each type of one place. |
| `put_states(c)` | Writes the attaches of each changed live place, and clears each mark. |
| `client_write(c, why)` | Makes the 3 calls. |
