# src/net/replica/client_take.c

This file takes one datagram of states.

## Two walks

The first walk checks each entry. It writes only the scratch of the check: `checks` and a mark of each index, which find an id twice.
Then a second walk keeps the states. So a refused datagram keeps no state.

## The window

The step of a datagram can pass `taken`, the newest step that the client took, by at most `window` steps. `taken` starts at `start`.
Each refusal for the window adds to `stalls`, and keeps its step in `late`. A take sets `stalls` to 0.
The take moves `top` only when it kept an entry, so a datagram of old entries only starts no rollback.

## Functions

| Function | Result |
| --- | --- |
| `check_window(c, step, why)` | Refuses a step past the window, and counts the stall. |
| `check_header(c, d, why)` | Checks the length, the version, the kind, the count, the step and the window. |
| `walk(c, k, count)` | Walks each entry, and refuses bytes after the last one. |
| `net_client_take(c, d, why)` | Takes the datagram. A refused one adds to `dropped`. |
| `net_client_get_stalls(c, why)` | Gives `stalls`, with the reason in `why`. |
