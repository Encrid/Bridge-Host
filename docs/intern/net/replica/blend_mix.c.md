# src/net/replica/blend_mix.c

This file mixes the fields of one type of a record with the same fields of an older record, by the `blend` of each field.

## The mix

Each float is read into a double, mixed, and then written back in its own size. So a float of 4 bytes is rounded once, at the write.
The quaternion and the angle follow `docs/extern/net/bridge_host_net_replication.h.md`, *The blend*.

## Functions

| Function | Result |
| --- | --- |
| `get_float(f, at)` | Reads the float field `f` of the record `at` as a double. |
| `put_float(f, at, value)` | Writes `value` into the float field `f` of the record `at`, in the size of the field. |
| `mix_angle(newest, older, blend)` | Wraps the arc from `newest` to `older` into -180 to 180, and moves `newest` by `blend` times the arc. Then it wraps the result into 0 to below 360. |
| `mix_quaternion(f, out, older, blend)` | Takes the 4 fields from `f` in `out` and in `older`. When the dot product is below 0, it flips the older parts. Then it mixes each part, and divides each by the length. |
| `replica_blend_layout(l, out, older, blend)` | Mixes each field of the layout `l` by its `blend`: 1 straight, 2 as an angle, and 3 as a quaternion. It skips a field of `blend` 0. |
