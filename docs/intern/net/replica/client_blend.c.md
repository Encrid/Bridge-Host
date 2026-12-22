# src/net/replica/client_blend.c

This file checks the blend of a client, and gives the state that a write of one place names.

## The blend

With `blend` at 0, a write names the newest state of the ring. Above 0, it names a record of `blended`.
That record is a copy of the newest state, and `blend_field` moves each field of `blend` 1 toward the older state.

The older state is the room before the newest in the ring. A cleared room has step 0: then the place holds 1 state, and the write names the newest state.
The step of a float of 4 bytes is found in a double, then rounded to a float. Each other field keeps the newest value.

## Functions

| Function | Result |
| --- | --- |
| `blend_field(f, out, older, blend)` | Moves one field of `blend` 1 in `out` toward the same field of `older`: `newest` plus `blend` times `older` minus `newest`. It skips a field of `blend` 0. |
| `blend_record(c, out, older)` | Blends each field of each type of the record `out` with `older`. |
| `client_check_blend(c, why)` | Refuses a blend outside 0 to below 1, or not a number, and a blend above 0 with 1 baseline. |
| `client_shape(n, c, w, why)` | Opens the shape of the client with `shape_open`. Then it refuses a blend above 0 when no field of a type has `blend` 1. |
| `client_blend(c, i)` | Gives the state that the attaches of place `i` name: the newest state, or its blend. |
