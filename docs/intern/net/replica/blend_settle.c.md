# src/net/replica/blend_settle.c

This file reads and writes a float field of a record, and tells whether a shown record has come to its newest record.

## Functions

| Function | Result |
| --- | --- |
| `replica_get_float(f, at)` | Reads the float field `f` of the record `at` as a double. |
| `replica_put_float(f, at, value)` | Writes `value` into the float field `f` of the record `at`, in the size of the field. |
| `near_field(f, out, newest)` | Gives true when no float of the field, 4 for a quaternion, is more than `0.5 / scale` from the newest one. An angle takes the short arc. A distance that is not a number is not near. |
| `replica_blend_settled(l, out, newest)` | Gives true when each field of a blend of the layout is near. |
