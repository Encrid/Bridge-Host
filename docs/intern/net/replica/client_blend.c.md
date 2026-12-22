# src/net/replica/client_blend.c

This file checks the blend of a client, and gives the state that a write of one place names.

## The blend

With `blend` at 0, or in an apply with a chain, a write names the newest state of the ring. Else `blended` holds 2 records of each place: the shown record, then the next one, which the write names.
A place with no shown record yet, `SHOWN_NONE`, takes a copy of the newest state. Then the next record is a copy of the shown one, and `replica_blend_step` of `blend_settle.c` moves each type of it once.

Only when the world takes the write does `client_blend_keep` copy the next record over the shown one. So a refused write leaves the shown record as it was.
The place is then `SHOWN_SETTLED` when the shown record is the newest state, else `SHOWN_MOVING`, and `client_moving` of `client_settle.c` marks it for the next apply.

The test archive `net-cut-keep` builds this file with `NET_CUT_KEEP_EARLY`, and no other cut. Then `client_blend` keeps the blend of a place before the world takes the write, as before the fix. The cut has no condition, so the measure of the branches sees no branch of it.

## Functions

| Function | Result |
| --- | --- |
| `client_check_blend(c, why)` | Refuses a blend outside 0 to below 1, or not a number, and a blend above 0 with 1 baseline. |
| `client_shape(n, c, w, why)` | Opens the shape of the client with `shape_open`. Then it refuses a blend above 0 when no field of a type has a blend. |
| `newest_of(c, i)` | Gives the newest state of place `i` in its ring. |
| `client_blend(c, i)` | Gives the state that the attaches of place `i` name: the newest state, or the next record, the shown record moved once. |
| `client_blend_keep(c, i)` | After the world takes the attaches of place `i`, keeps the next record as the shown one, and sets `shown`. |
