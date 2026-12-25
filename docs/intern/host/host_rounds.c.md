# src/host/host_rounds.c

This file holds the limit of the rounds. The limit is a number of 32 bits with no sign, and the count of the rounds has 64 bits, so no count wraps.

## Functions

| Function | Result |
| --- | --- |
| `host_has_rounds` | Tells if a run of `rounds` rounds has one left after `ran` rounds. 0 is no limit. |
