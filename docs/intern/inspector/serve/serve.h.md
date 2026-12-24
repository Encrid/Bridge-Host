# src/inspector/serve/serve.h

This header gives the state of the server of the inspector.

| Type | Content |
| --- | --- |
| `serve_slot_t` | One connection: its socket, its room for the request and its room for the answer. `got` counts the bytes read, `out_len` the bytes of the answer, and `sent` those written. |
| `struct inspector_server` | The inspector, the socket that listens, the slots and their rooms, the size of each room, the bounds, the port and the address. |

`SERVE_HEAD_ROOM` is 160, the room of the head of an answer. `SERVE_BACKLOG` is 64, the queue of connections that the system keeps.
