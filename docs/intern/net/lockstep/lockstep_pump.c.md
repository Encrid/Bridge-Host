# src/net/lockstep/lockstep_pump.c

This file reads the datagrams that came, and sends a datagram to each peer.

## Functions

| Function | Result |
| --- | --- |
| `receive_all(l)` | Takes at most `LOCKSTEP_RECEIVE_MOST` datagrams, until the transport has none. Gives -1 when the transport failed. |
| `net_lockstep_pump(l)` | Receives, then sends to each peer that this peer talks to. |
| `net_lockstep_get_desync(l, d)` | Gives the desync. |
| `net_lockstep_get_counts(l, c)` | Gives the counts. |
