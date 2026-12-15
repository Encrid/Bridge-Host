# src/net/replica/server_take.c

This file takes one datagram of acks.

## All or nothing

The take checks the whole datagram first: its kind, its length and each id. Then it takes each ack.
An ack of an id that the seat does not hold, or of a step that the ring no longer keeps, changes nothing.

## Functions

| Function | Result |
| --- | --- |
| `check_entries(s, g, count, why)` | Refuses an ack of an id outside the range. |
| `check_acks(s, client, d, why)` | Checks the client, the header and the length. |
| `take_state(s, client, slot, step)` | Makes the kept state of `step` the acked state. |
| `take_ack(s, client, at)` | Takes one ack. An ack of the end clears the seat and the ring. |
| `net_server_take(s, client, d, why)` | Takes the datagram, or counts it as dropped. |
