# src/net/replica/say.c

This file writes the reason of a refusal.

## Functions

| Function | Result |
| --- | --- |
| `replica_say(why, fault, ...)` | Writes the line into `why`, of `NET_WHY_MOST` bytes, and gives false. |
| `replica_fail(why, fault, ...)` | Writes the line, and gives `NET_REFUSED`. |
