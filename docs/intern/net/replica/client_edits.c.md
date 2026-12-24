# src/net/replica/client_edits.c

This file limits the edits of a client. A client writes the states of its places in 1 call of the world, whose count has 32 bits.

## Functions

| Function | Result |
| --- | --- |
| `client_check_edits(c, why)` | Refuses a client whose attaches can pass 4294967295, the most edits that 1 write can count. |
