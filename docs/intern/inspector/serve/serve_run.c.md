# src/inspector/serve/serve_run.c

This file runs one serve, and stops the server.

## Functions

| Function | Result |
| --- | --- |
| `serve_close_slot(slot)` | Closes the socket of a slot, and empties it. |
| `take_connections(v)` | Puts a waiting connection into each free slot, until none waits. |
| `inspector_serve(v)` | Takes the connections, then serves each slot. Each slot may answer while the answers stay below `requests`. |
| `inspector_get_port(v)` | Gives the port, or 0 for null. |
| `inspector_stop(v)` | Closes each slot and the socket, then frees the server. |
