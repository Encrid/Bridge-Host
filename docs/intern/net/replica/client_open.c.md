# src/net/replica/client_open.c

This file opens and closes a client.

## The memory

The client takes, for each entity, a place, an id, a ring and an edit of each type.
It takes `history` inputs. `client_bytes` counts them in 128 bits, and the open checks the bound first.

## Functions

| Function | Result |
| --- | --- |
| `check_client(c, w, t, why)` | Checks the calls, the identity, `input_bytes` and `history`. |
| `client_bytes(c)` | Gives the bytes that the client takes. |
| `take_memory(c, identity)` | Takes each room, and copies the identity. |
| `net_client_open(c, w, t, why)` | Opens the client, or gives null with the reason. |
| `net_client_close(c)` | Frees the client. |
