# src/net/replica/blend_mix.c

This file moves the fields of one type of a shown record toward the newest record, by the `blend` of each field.

## The mix

Each float is read into a double, mixed, and then written back in its own size.
A mix is `newest * (1 - blend) + shown * blend`, which stays finite for finite values. The form `newest + blend * (shown - newest)` can pass the range in the difference.
The quaternion and the angle follow `docs/extern/net/bridge_host_net_replication.h.md`, *The blend*.

## Functions

| Function | Result |
| --- | --- |
| `mix_angle(newest, shown, blend)` | Wraps both angles into -360 to 360, and the arc between them into -180 to 180. Then it moves `newest` by `blend` times the arc, and wraps the result into 0 to below 360. |
| `put_unit(f, out, q)` | Divides the 4 parts of `q` by the largest one, then by the length, and writes them into the 4 fields from `f`. A zero quaternion is written as it is. Gives true when a part changes its bytes. |
| `mix_quaternion(f, out, newest, blend)` | Takes the 4 fields from `f`. When the dot product is below 0, it flips the shown parts. Then it mixes each part, and gives the result of `put_unit`. |
| `mix_field(f, out, newest, blend)` | Copies a field of `blend` 0 from `newest`, and gives false. It mixes a field of 1 straight, 2 as an angle, and 3 as a quaternion. When the float of an angle rounds to 360, it writes 0. Gives true when the stored bytes change. |
| `replica_blend_layout(l, out, newest, blend)` | Gives each field of the layout `l` to `mix_field`. It skips the 3 fields after a quaternion, which `mix_quaternion` takes. Gives true when a field of a blend changes its bytes. |
