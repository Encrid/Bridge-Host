# src/net/replica/client_blend.c

This file checks the blend of a client, and gives the state that a write of one place names.

## The blend

With `blend` at 0, or in an apply with a chain, a write names the newest state of the ring. Else it names the shown record of the place in `blended`.
A place with no shown record yet, `SHOWN_NONE`, takes a copy of the newest state. Then `replica_blend_layout` of `blend_mix.c` moves the shown record toward the newest state.
When `replica_blend_settled` finds no field far from the newest value, `settle` copies the newest state, and the place is `SHOWN_SETTLED`. Else it is `SHOWN_MOVING`, and `client_moving` of `client_settle.c` marks it for the next apply.

## Functions

| Function | Result |
| --- | --- |
| `client_check_blend(c, why)` | Refuses a blend outside 0 to below 1, or not a number, and a blend above 0 with 1 baseline. |
| `client_shape(n, c, w, why)` | Opens the shape of the client with `shape_open`. Then it refuses a blend above 0 when no field of a type has a blend. |
| `settle(c, out, newest)` | Gives true, and copies `newest` over `out`, when each type of the record is settled by `replica_blend_settled`. |
| `client_blend(c, i)` | Gives the state that the attaches of place `i` name: the newest state, or its shown record, moved once. |
