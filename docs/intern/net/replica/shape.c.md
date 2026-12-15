# src/net/replica/shape.c

This file checks the shared config, and maps an id to its slot.

## The slot

The slot of an id is its index minus `first`. An id outside the range has no slot.
A generation of 0 or `UINT32_MAX` has no slot either: Bridge makes no entity of either.

## Functions

| Function | Result |
| --- | --- |
| `check_numbers(c, why)` | Checks the types, the range, `baselines` and `mtu`. |
| `shape_open(s, c, w, why)` | Checks the config, takes the types, and checks that `mtu` holds the largest entry. |
| `shape_close(s)` | Frees the rooms of the shape. |
| `shape_kept(s, ring, k)` | Gives the kept state `k` of a ring. |
| `shape_slot(s, id, slot)` | Writes the slot of `id`, and gives false for an id outside the range. |
