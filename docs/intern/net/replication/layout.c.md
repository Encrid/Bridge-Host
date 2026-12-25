# src/net/replication/layout.c

This file checks a layout, and gives the most bytes of its delta.

## Functions

| Function | Result |
| --- | --- |
| `check_size(f)` | Checks the size of each kind: 1, 2, 4 or 8 bytes for an integer, and 4 or 8 for a float. A float also needs a finite scale above 0. |
| `check_field(l, i, from, why)` | Checks field `i`: its kind and size, and that it starts at `from` or later, and ends within the state. |
| `check_blend(l, i, why)` | Gives false, with the reason, when the `blend` of field `i` does not fit its fields. 1 and 2 take a float. 3 takes the first of 4 floats of one size, each right after the one before it, and the 3 after it have `blend` 0. |
| `net_layout_check(l, why)` | Checks the count, then each field, in order: its place, then its blend. |
| `net_delta_most(l)` | Adds `VARINT_MOST` for the mask and for each number, and the size of each field of bytes. |
