# src/net/lockstep/lockstep_step.c

This file takes an input and a sum, and gives a step.

## A missing check

A check is due after each step whose number `check_every` divides. The step after it waits until the sum is there.
Thus each peer gives the sum of each such step, and no peer runs far past a step that it did not check.

## Functions

| Function | Result |
| --- | --- |
| `net_lockstep_input(l, bytes)` | Puts the input into the stream of this peer. |
| `is_check_missing(l)` | Tells if the last step needs a sum that is not there. |
| `net_lockstep_step(l, step, inputs)` | Copies the inputs of the next step, when each peer gave one. |
| `net_lockstep_check(l, sum)` | Puts the sum into the stream of this peer, which compares it. |
