# src/net/chain/chain_open.c

This file opens and closes a chain, and finds the slot of a step.

## Functions

| Function | Result |
| --- | --- |
| `check_config(c, w, why)` | Counts the 5 calls that the chain needs with no branch for each, then checks `keyframe` and `history`. |
| `net_chain_open(c, w, why)` | Takes the chain and its slots, all zero. |
| `net_chain_close(c)` | Frees the memory of each slot, the slots and the chain. |
| `chain_get_slot(c, step)` | The slot of `step % history`. |
| `chain_holds(c, step)` | Compares the step with `first` and `count`. |
