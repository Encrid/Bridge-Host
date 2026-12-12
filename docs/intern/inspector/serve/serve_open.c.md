# src/inspector/serve/serve_open.c

This file opens the server.

## Functions

| Function | Result |
| --- | --- |
| `check_counts(s)` | Gives the reason for a `connections`, `requests` or `write` of 0, or null. |
| `check_socket(s, why)` | Refuses an address off the loopback without `remote`, and a count of 0. |
| `take_memory(v, in, s)` | Takes the slots, and one block for their rooms. A room of a request holds `INSPECTOR_HEAD_MOST` and the `bytes` of the inspector. A room of an answer holds the head and the `room` of the inspector. |
| `take_socket(v, s)` | Opens the socket that listens, and reads the port that the system gave. |
| `inspector_listen(in, s, why)` | Checks the settings, takes the memory, then the socket. Stops what it took when one of them is refused. |
