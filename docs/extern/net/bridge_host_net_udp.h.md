# include/net/bridge_host_net_udp.h

This header gives `net_udp`, a transport of datagrams over UDP and IPv4 for the lockstep of `bridge_host_net.h`.
A host links `net_udp.a`, `net.a` and `os.a` of mosl. The header includes `os.h` of mosl.
A host such as Unreal can give its own transport. `net_udp` serves the tests, and a host that has none.

## The address book

The book gives the address of each peer, in the order of the numbers of the peers. The entry of this peer is its own address.
The transport sends a datagram for peer `n` to entry `n`. It gives the number of the entry whose address sent a datagram.
A datagram from an address out of the book is skipped. Thus a stranger cannot speak as a peer.

## net_udp_t

`net_udp_t` holds the socket, the book and a room of one datagram of `OS_DATAGRAM_MOST` bytes. Its fields are private.

## net_udp_open

`net_udp_open` opens a socket of UDP at `at`. A port of 0 lets the system choose a free port.
A lack of memory, or a refused socket, gives null. The reason goes into `why`, which has `NET_WHY_MOST` bytes.

## net_udp_get_address

`net_udp_get_address` writes the address of the socket into `*at`, and gives 0. It gives -1 when the system refuses.
A peer gives this address to the other peers for their books.

## net_udp_set_book

`net_udp_set_book` copies `peers` entries from `book`. It gives 0.
It gives -1 when `peers` is out of 2 to `NET_PEERS_MOST`. Then `why` holds the reason.
Set the book before the first call of the transport. A transport with no book sends nothing, and skips each datagram.

## net_udp_wait

`net_udp_wait` waits at most `nanos` nanoseconds until a datagram can be read. It gives 0 when one can, 1 when the time ran out, and -1 when the system refuses.
A host with no other work can call it between 2 pumps, so it does not spin.

## net_udp_get_transport

`net_udp_get_transport` gives the transport for `net_lockstep_open`. Its `ud` is `u`.

| Call | Result |
| --- | --- |
| `send` | Sends the datagram to the address of the peer. Gives the bytes sent, or 0 when the buffers of the system are full. Gives -1 for a number past the book, or a refusal. |
| `receive` | Takes the next datagram from a known address, and writes the number of its peer. It skips at most 64 others at each call. Gives 0 when none waits, and -1 for a refusal. |

## net_udp_get_skipped

`net_udp_get_skipped` counts the datagrams that the transport skipped. A datagram is skipped when its address is not in the book, or when it is longer than the room.

## net_udp_close

`net_udp_close` closes the socket and frees the transport. It takes null.

## Messages

`net_udp_open` and `net_udp_set_book` write these reasons into `why`:

- `no memory for the transport`, or `no memory for the datagram`
- `no socket at port <n>`
- `peers is <n>: from 2 to 64`
