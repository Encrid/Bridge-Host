# src/net/replica/shape_types.c

This file finds each replicated type in the world, and lays out the record.

## The largest entry

The largest entry is the kind, the id, 2 varints and the largest delta of each type.
`mtu` and `budget` must hold it with the header, so the schedule never gives `NET_TOO_LARGE`.

## Functions

| Function | Result |
| --- | --- |
| `judge(got, f, size)` | Gives the fault of a type that the world told, or null. |
| `take_type(s, i, t, why)` | Checks the layout and finds the type. It copies the fields, so the host may free its config. |
| `shape_types(s, c, why)` | Takes each type, and sums the record and the largest entry. A record past 32 bits of bytes is refused. |
| `shape_budget(s, budget, why)` | Checks that `budget` holds the header and the largest entry. |
