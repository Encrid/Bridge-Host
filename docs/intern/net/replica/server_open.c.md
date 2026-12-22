# src/net/replica/server_open.c

This file opens and closes a server.

## The memory

The server takes itself, and for each entity a spot, a record and a candidate. For each client and entity it takes a seat, the acked record and a ring.
It also takes the rooms of the tables, the changes and the shape. `server_bytes` sums each term in 128 bits before any allocation.

## Functions

| Function | Result |
| --- | --- |
| `check_server(c, w, t, why)` | Checks the calls, `clients`, `tables`, `changes` and `importance`. An importance of 0 would hold each entity under the budget for good. |
| `server_bytes(s)` | Gives the bytes that the server takes. |
| `take_memory(s, why)` | Takes each room. A missing room refuses the open with `no memory for <part>`, the first one that is missing. |
| `net_server_open(c, w, t, why)` | Opens the server, or gives null with the reason. |
| `net_server_close(s)` | Frees the server. |
