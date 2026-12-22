# src/net/replica/server_take.c

This file takes one datagram of acks.

## All or nothing

The take checks the whole datagram first: its kind, its length and each id. Then it takes each ack.
An ack of an id that the seat does not hold, or of a step that the ring no longer keeps, changes nothing.

## The refusal rule

In `tests/cases/net/replica.toml`, a seed list makes datagrams of acks for the server.
The server must give a reason for each refusal, and keep its seats, base, rings and `received`.
Only `dropped` changes, by 1.
After each datagram, the rows put back the state of the server. Thus each datagram starts from the same state.

## Functions

| Function | Result |
| --- | --- |
| `check_entries(s, g, count, why)` | Refuses an ack of an id outside the range. |
| `check_acks(s, client, d, why)` | Checks the client, the header and the length. |
| `take_state(s, client, slot, step)` | Makes the kept state of `step` the acked state. |
| `take_ack(s, client, at)` | Takes one ack. An ack of the end clears the seat and the ring. |
| `net_server_take(s, client, d, why)` | Takes the datagram, or counts it as dropped. |
