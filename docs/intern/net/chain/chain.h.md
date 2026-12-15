# src/net/chain/chain.h

This header holds the inside of a chain.

| Name | Content |
| --- | --- |
| `chain_slot_t` | One link, with `room`, the memory of its image, and `size`, the bytes of that memory. |
| `struct net_chain` | The calls of the world, the slots, `keyframe`, `history`, `first`, the oldest held step, and `count`, the held links. |

The link of a step lives in the slot `step % history`. The held steps are `first` to `first + count - 1`.

## Functions

| Function | Result |
| --- | --- |
| `chain_get_slot(c, step)` | The slot of a step. |
| `chain_holds(c, step)` | True when the chain holds the link of the step. |
