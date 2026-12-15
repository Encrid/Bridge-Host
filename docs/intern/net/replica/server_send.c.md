# src/net/replica/server_send.c

This file writes and sends the datagrams that the schedule filled.

## Functions

| Function | Result |
| --- | --- |
| `mark_sent(s, client, slot)` | Keeps the sent state in the ring of the client, and counts it as newer than the ack. |
| `put_entries(s, client, n, d)` | Writes each entry of the datagram `d`. The schedule kept the entries within `mtu`. |
| `send_one(s, client, n, d)` | Writes the header and the entries, and sends the datagram. |
| `server_send(s, client, n)` | Sends each datagram of the step. A held candidate waits for a later step. |
