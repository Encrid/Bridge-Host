# src/net/replica/client_take.c

This file takes one datagram of states.

## Two walks

The first walk checks each entry, and writes only the mark of the take in each place.
Then a second walk keeps the states. So a refused datagram keeps no state.

## Functions

| Function | Result |
| --- | --- |
| `check_header(d, why)` | Checks the length, the version, the kind, the count and the step. |
| `walk(c, k, count)` | Walks each entry, and refuses bytes after the last one. |
| `net_client_take(c, d, why)` | Takes the datagram. A refused one adds to `dropped`. |
