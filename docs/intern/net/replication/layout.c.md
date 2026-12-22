# src/net/replication/layout.c

This file checks a layout, and gives the most bytes of its delta.

## Functions

| Function | Result |
| --- | --- |
| `check_size(f)` | Checks the size of each kind: 1, 2, 4 or 8 bytes for an integer, and 4 or 8 for a float. A float also needs a finite scale above 0. |
| `check_field(l, i, from, why)` | Checks field `i`: its kind and size, and that it starts at `from` or later, and ends within the state. |
| `check_blend(f, i, why)` | Gives false, with the reason, when the `blend` of field `i` passes the kind: only a float takes 1. |
| `net_layout_check(l, why)` | Checks the count, then each field, in order: its place, then its blend. |
| `net_delta_most(l)` | Adds `VARINT_MOST` for the mask and for each number, and the size of each field of bytes. |
