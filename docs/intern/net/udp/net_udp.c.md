# src/net/udp/net_udp.c

This file gives the 2 calls of the transport.

## The receive

1. The receive reads one datagram into the room of the transport. It reads the full datagram, so the system cuts none.
2. `find_peer` looks for the address of the sender in the book.
3. The receive copies a datagram that fits the room of the caller from a sender in the book. It gives its size.
4. Otherwise it counts the datagram in `skipped`, and reads the next one, at most `NET_UDP_SKIP_MOST` times.

## Functions

| Function | Result |
| --- | --- |
| `send_datagram(ud, peer, bytes, len)` | Sends to the entry of `peer`. A number from `peers` gives -1. |
| `find_peer(u, from)` | Gives the entry whose port and IP are those of `from`, or `peers` when none is. |
| `receive_datagram(ud, peer, room, len)` | Gives the size of the next datagram that it takes, 0, or -1. |
| `net_udp_get_transport(u)` | Gives the 2 calls with `ud` set to `u`. |
| `net_udp_get_skipped(u)` | Gives `skipped`. |
