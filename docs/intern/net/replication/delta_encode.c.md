# src/net/replication/delta_encode.c

This file writes the delta of one state.

## The encode

1. `get_mask` compares each field of the 2 states. A float that cannot be quantized stops the encode.
2. No bit in the mask gives 0, and writes nothing.
3. The encode writes the mask as a varint, then each field of the mask, in the order of the layout.

## Functions

| Function | Result |
| --- | --- |
| `differs(f, base, now)` | Gives 1 when the field differs, 0 when not, or `NET_REFUSED`. |
| `get_mask(l, base, now, mask)` | Sets one bit of `*mask` for each field that differs. Gives 0, or `NET_REFUSED`. |
| `put_field(f, base, now, out)` | Writes one field, and gives its bytes. |
| `net_delta_encode(l, base, now, out)` | Gives the bytes of the delta, 0, or `NET_REFUSED`. |
