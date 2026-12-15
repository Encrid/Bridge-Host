# src/net/chain/chain_restore.c

This file restores the world to a held step, and reads a link.

## Functions

| Function | Result |
| --- | --- |
| `find_full(c, step, at)` | Walks back from the step to `first`, and gives true at the newest full image. |
| `net_chain_restore(c, step)` | Applies that full image, then each delta up to the step, and drops the links after the step. |
| `net_chain_get_link(c, step, link)` | Copies the link of a held step. |
