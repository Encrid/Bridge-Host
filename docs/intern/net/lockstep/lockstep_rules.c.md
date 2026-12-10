# src/net/lockstep/lockstep_rules.c

This file gives the place of a stream and of an ack, and the rule of the topology.

## The rule of the topology

`lockstep_is_forwarded(c, sender, origin, receiver)` tells if `sender` sends the records of `origin` to `receiver`.
A peer never sends to itself, and never sends a peer its own records.

| `topology` | `sender` | True when |
| --- | --- | --- |
| `NET_MESH` | Each | `origin` is `sender`. |
| `NET_RELAY` | Not the relay | `origin` is `sender`, and `receiver` is the relay. |
| `NET_RELAY` | The relay | Always. |

## Functions

| Function | Result |
| --- | --- |
| `lockstep_get_stream(l, origin, stream)` | Gives the stream of `origin`. |
| `lockstep_get_acked(l, dest, origin, stream)` | Gives the ack of `dest` for the stream of `origin`. |
| `lockstep_is_forwarded(c, sender, origin, receiver)` | Gives the rule above. |
| `lockstep_is_talking(c, peer)` | Tells if this peer sends datagrams to `peer`: each other peer in a mesh, only the relay or from the relay in a relay. |
| `lockstep_count_acks(c, sender, receiver)` | Gives the count of the streams that `sender` sends to `receiver`: the acks of a datagram from `receiver`. |
