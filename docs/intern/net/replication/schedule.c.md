# src/net/replication/schedule.c

This file orders the candidates of one client, and fills the datagrams of one step.

## The order

`qsort` gets a total order: the priority, the id, the bytes, the importance, then the last send.
2 candidates that tie on each key are equal in each field, so their order changes no result. Thus each `qsort` gives the same array.

## The fill

`place` puts a candidate into the open datagram when the room and the budget hold it.
Else it opens a datagram, if the budget is not passed. Else the candidate is held.
A delta that cannot fit an empty datagram is too large, and spends nothing.

## Functions

| Function | Result |
| --- | --- |
| `get_priority(c, step)` | Gives the importance times the steps since the last send. The steps stop at `UINT32_MAX`. |
| `order(a, b)` | Gives 1, 0 or -1, as `a` is above, equal to, or below `b`. |
| `compare(one, two)` | Gives the order of 2 candidates for `qsort`. |
| `place(f, b, bytes)` | Gives the datagram of a delta, `NET_HELD` or `NET_TOO_LARGE`. |
| `net_schedule(c, count, b)` | Checks the budget, sets each priority, sorts, and places each candidate in order. |
