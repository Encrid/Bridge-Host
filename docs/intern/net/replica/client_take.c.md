# src/net/replica/client_take.c

This file takes one datagram of states.

## Two walks

The first walk checks each entry. It writes only the scratch of the check: `checks` and a mark of each index, which find an id twice.
Then a second walk keeps the states. So a refused datagram keeps no state.

## The window

The step of a datagram can pass `taken`, the newest step that the client took, by at most `window` steps. `taken` starts at `start`.

## Functions

| Function | Result |
| --- | --- |
| `check_header(c, d, why)` | Checks the length, the version, the kind, the count, the step and the window. |
| `walk(c, k, count)` | Walks each entry, and refuses bytes after the last one. |
| `net_client_take(c, d, why)` | Takes the datagram. A refused one adds to `dropped`. |
