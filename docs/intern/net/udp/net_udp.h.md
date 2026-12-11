# src/net/udp/net_udp.h

This header gives the state of the transport `net_udp`.

| Field of `struct net_udp` | Content |
| --- | --- |
| `socket` | The socket of UDP. |
| `datagram` | A room of `OS_DATAGRAM_MOST` bytes. A receive reads each datagram into it first. |
| `skipped` | The count of the datagrams that the receive skipped. |
| `peers` | The count of the entries of the book. It is 0 until `net_udp_set_book`. |
| `pad` | Unused. |
| `book` | The address of each peer. |

`NET_UDP_SKIP_MOST`, 64, is the most datagrams that one receive skips. Thus a flood of strangers cannot hold the pump.
