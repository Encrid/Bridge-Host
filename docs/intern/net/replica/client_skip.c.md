# src/net/replica/client_skip.c

This file reads an old entry whole, so that the take can skip it.

## The length

An old entry may have no base that the client keeps. So the skip reads only the length of each delta: its mask, then a varint or the bytes of each field.
The checks of the varints of the entry are the same as for a state.

## Functions

| Function | Result |
| --- | --- |
| `skip_field(f, r)` | Reads the varint or the bytes of one field. |
| `skip_delta(l, r)` | Reads the mask of a delta, and each field of it. A mask of 0, or of a field past the layout, is refused. |
| `client_varints(c, k, base, mask)` | Reads the base step and the mask of the types, and checks both. The state reads them too. |
| `client_skip(c, k)` | Reads an old state whole, and keeps nothing. |
