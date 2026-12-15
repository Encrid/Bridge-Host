# src/net/chain/chain_keep.c

This file takes the link of a step.

1. `net_chain_keep` refuses a step that does not follow the last link. It copies the link before the step, since a history of 1 reuses its slot.
2. When the chain is full, it drops the oldest link, whose slot the step takes.
3. `take_link` reads the tick, chooses a full image or a delta, and asks the length with a null buffer.
4. `make_room` grows the memory of the slot with `realloc`, and keeps it for later links.
5. The take writes the image. Then the checksum of the world goes into the link.

The link changes only after each call succeeds, so a refused keep leaves the chain as it was, less a dropped oldest link.

## Functions

| Function | Result |
| --- | --- |
| `make_room(s, bytes)` | Gives true when the slot holds `bytes`, after it grows the memory if needed. False with no memory. |
| `take(c, prev, at, len)` | A full image with no `prev`, else a delta since the tick of `prev`. |
| `take_link(c, s, prev, step)` | Takes the image and the checksum of a step into its slot. 0, or `NET_REFUSED`. |
| `net_chain_keep(c, step)` | Keeps the link of a step. |
