# src/net/chain/join.c

This file joins a new world to a game from a full image.

## Functions

| Function | Result |
| --- | --- |
| `net_join(w, at, len, why)` | Counts the 3 calls that the join needs with no branch for each, then seeds, loads and applies. The first fault stops it, and gives its reason. |
