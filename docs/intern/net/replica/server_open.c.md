# src/net/replica/server_open.c

This file opens and closes a server.

## The memory

The server takes, for each entity, a spot, a record and a candidate.
For each client and entity it takes a seat, the acked record and a ring. `server_bytes` sums them in 128 bits before any allocation.

## Functions

| Function | Result |
| --- | --- |
| `check_server(c, w, t, why)` | Checks the calls, `clients`, `tables` and `changes`. |
| `server_bytes(s)` | Gives the bytes that the server takes. |
| `take_memory(s)` | Takes each room. It gives false when one is missing. |
| `net_server_open(c, w, t, why)` | Opens the server, or gives null with the reason. |
| `net_server_close(s)` | Frees the server. |
