# src/net/replica/server_step.c

This file runs one step of the server.

## Functions

| Function | Result |
| --- | --- |
| `take_acks(s)` | Takes each datagram of acks that waits, at most `RECEIVE_MOST`. |
| `serve(s, client, why)` | Picks the candidates of a client, schedules them and sends them. The budget always holds the largest entry, so the schedule never refuses it. |
| `net_server_step(s, step, why)` | Takes the acks, reads the world, and serves each client. |
| `net_server_get_counts(s, c)` | Gives the counts. |
