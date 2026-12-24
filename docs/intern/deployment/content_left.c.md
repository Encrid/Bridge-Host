# src/deployment/content_left.c

A look that fails at one content path can already have met files of the paths before it. Each such file keeps its note `found`.
So the next look loads them, also when their bytes are the same.

## Functions

| Function | Result |
| --- | --- |
| `content_take_left` | Gives the count of the files that a look before this one met and did not load. |
