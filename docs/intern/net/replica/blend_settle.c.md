# src/net/replica/blend_settle.c

This file reads and writes a float field of a record, and tells whether a shown record has come to its newest record.

The test archive `net-cut` builds it with `NET_CUT_NEAR_ONLY` and `NET_CUT_QUAT_RAW`. Then `replica_blend_step` settles only on the near test, and a quaternion is near only to the newest one as it is, as before the fix. The false variants of the blend rules run on that archive.

## Functions

| Function | Result |
| --- | --- |
| `replica_get_float(f, at)` | Reads the float field `f` of the record `at` as a double. |
| `replica_put_float(f, at, value)` | Writes `value` into the float field `f` of the record `at`, in the size of the field. Gives true when the stored bytes change. |
| `near_field(f, out, newest)` | Gives true when no float of the field, 4 for a quaternion, is more than `0.5 / scale` from the newest one. An angle takes the short arc. A quaternion compares with the newest one scaled to length 1, as the mix gives one of length 1. When the newest one has length 0, it gives true. A distance that is not a number is not near. |
| `replica_blend_settled(l, out, newest)` | Gives true when each field of a blend of the layout is near. |
| `replica_blend_step(l, out, newest, blend)` | Moves `out` once with `replica_blend_layout`. Then it copies `newest` over `out` and gives true, when the mix left the bytes of each field of a blend as they were. It does so too when each such field is near. |
