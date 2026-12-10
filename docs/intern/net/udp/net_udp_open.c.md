# src/net/udp/net_udp_open.c

This file opens and closes the transport, and sets its book.

## The open

1. The open takes the transport, then the room of one datagram.
2. It opens a socket of UDP at the address that the caller gives.
3. When one of them fails, it frees what it took, and gives null with the reason.

## Functions

| Function | Result |
| --- | --- |
| `net_udp_open(at, why)` | Gives the transport, or null. |
| `net_udp_get_address(u, at)` | Gives the address of the socket. |
| `net_udp_set_book(u, book, peers, why)` | Copies the book, or refuses a count of peers out of 2 to 64. |
| `net_udp_wait(u, nanos)` | Waits for a datagram. |
| `net_udp_close(u)` | Frees each part. It takes null, and a transport that the open took only in part. |
