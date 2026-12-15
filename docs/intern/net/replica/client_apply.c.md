# src/net/replica/client_apply.c

This file writes the taken states into the world, at once or by a rollback.

## The step of the write

With a chain, the write goes at the newest step that the client took. It goes after the step of the last apply, so a later apply never loses it.
Before `now`, the chain restores that step, the write applies, and each later step runs again with its input.

## Functions

| Function | Result |
| --- | --- |
| `find_input(c, step, input)` | Finds the kept input of a step, or gives false. |
| `rerun(c, chain, now, why)` | Runs each step after the write again, and keeps it in the chain. |
| `roll(c, chain, now, why)` | Restores, writes, and runs again. |
| `net_client_apply(c, chain, now, why)` | Writes each taken state, at once or by `roll`. |
| `net_client_input(c, step, input)` | Keeps the input of a step, in the room of the step modulo `history`. |
