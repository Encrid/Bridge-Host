# src/net/replica/client_write.c

This file writes the places into the world.

## The order

The writes go in 3 phases: the destroys, then the spawns at the ids of the server, then the attaches.
So a spawn finds its index free when the old entity there ended. The attaches name the state that `client_blend` gives: the newest state of each ring, or its blend.

## A refusal

The client keeps the result of a phase only after the world took it. A refused phase changes no place, and each later phase waits.
A place stays `dirty` until its attaches are taken, so the next apply writes it again. The ack of the client does not change that.

The test archive `net-cut` builds this file with `NET_CUT_KEEP_EARLY`. Then `put_one` keeps the blend of a place before the world takes the write, as before the fix.

## Functions

| Function | Result |
| --- | --- |
| `wants(p, phase)` | Tells whether a place has a write in a phase: a destroy of the entity that the world holds, a spawn, or the attaches. |
| `put_one(c, i, phase, n)` | Writes the destroy, the id or the attaches of one place, and gives how many. The attaches name the state of `client_blend`. |
| `put_edits(c, phase)` | Writes the edits or the ids of a phase. |
| `commit(c, phase)` | Keeps the result of a phase that the world took: `world` is 0 after a destroy, the id after a spawn. After the attaches, `client_blend_keep` keeps the blend of each written place, and no place is dirty. |
| `client_write(c, why)` | Runs the 3 phases, and stops at the first refusal. |
