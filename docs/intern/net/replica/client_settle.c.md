# src/net/replica/client_settle.c

This file finds the shown records that are not settled, so that each apply with no chain moves them.

## Functions

| Function | Result |
| --- | --- |
| `client_moving(c)` | Marks each live place in the world whose shown record is `SHOWN_MOVING` to write, and gives their count. With no blend, it marks nothing and gives 0. |
