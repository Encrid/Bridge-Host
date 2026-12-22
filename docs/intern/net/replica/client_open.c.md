# src/net/replica/client_open.c

This file opens and closes a client.

## The memory

The client takes itself and the copy of `identity`. For each entity it takes 2 places, an id, a mark, a ring and an edit of each type.
It takes `history` inputs, a blended record for each entity when `blend` is above 0, and the rooms of the shape. `client_bytes` counts each term in 128 bits, and the open checks the bound first.

## Functions

| Function | Result |
| --- | --- |
| `check_client(c, w, t, why)` | Checks the calls, the identity, `input_bytes` and `history`, then the blend with `client_check_blend`. |
| `client_bytes(c, identity)` | Gives the bytes that the client takes. |
| `take_memory(c, identity, blend)` | Keeps the blend, takes each room, and copies the identity. |
| `net_client_open(c, w, t, why)` | Opens the client, or gives null with the reason. It opens the shape and checks the fields of the blend with `client_shape`. |
| `net_client_close(c)` | Frees the client. |
