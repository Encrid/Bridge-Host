# src/net/replication/delta_decode.c

This file reads the delta of one state, and applies it.

## Two walks

`walk` reads the mask and each field of the mask. The first walk only checks, and writes nothing.
The second walk reads the same bytes again, and writes each field. Thus a bad delta leaves the state as it was.
The fields do not overlap, so a field that the second walk writes changes no field that it reads later.

## Functions

| Function | Result |
| --- | --- |
| `take_bytes(f, state, r, apply)` | Takes the bytes of a field. Gives false when fewer bytes are left. |
| `take_field(f, state, r, apply)` | Takes one field: its bytes, or its delta added to the code of the acked state. |
| `take_mask(l, r, mask)` | Reads the mask. Gives false when no bit is set, or when a bit is at `count` or above. |
| `walk(l, state, r, apply)` | Reads the whole delta, and writes it when `apply` is true. |
| `net_delta_decode(l, state, bytes, len)` | Gives the bytes of the delta, or `NET_REFUSED`. |
