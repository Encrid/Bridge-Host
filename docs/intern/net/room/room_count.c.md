# src/net/room/room_count.c

This file counts the items of a room from 2 counts of 32 bits. A product or a sum that wraps gives a room that is too small.

The test program `net-room-rules-cut` holds the same 2 functions with a result that wraps, in place of this file.

## Functions

| Function | Result |
| --- | --- |
| `net_times(a, b)` | Gives the product, which always fits in 64 bits. |
| `net_plus(a, b)` | Gives the sum, or 4294967295 for a larger sum. |
