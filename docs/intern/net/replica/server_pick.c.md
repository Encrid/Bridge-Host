# src/net/replica/server_pick.c

This file finds the entities to send to one client.

## The end

A held entity whose id the client should no longer hold gets an end. That is a destroyed entity, a new id at its index, or an entity that is no longer relevant.
The seat keeps the end until the client acks it. So a new entity at the index waits for that ack.

## Functions

| Function | Result |
| --- | --- |
| `is_relevant(s, client, id)` | Asks `relevant`, when the host gave it. |
| `needs_state(s, slot, e)` | True for a new entity, an entity with no ack, or one that changed after the ack. |
| `pick_one(s, client, slot, n)` | Makes the candidate of one entity, and gives 1, 0, or `NET_REFUSED`. |
| `server_pick(s, client, why)` | Gives the count of candidates. |
