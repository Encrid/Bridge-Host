# include/inspector/bridge_host_inspector_serve.h

This header gives the socket of the inspector: a server of TCP that answers the HTTP framing of `bridge_host_inspector.h`.
A host links `inspector_serve.a`, `inspector.a` and `os.a` of mosl. The archive `inspector.a` alone calls no function of the system.

## The serve

The host calls `inspector_serve` when no phase runs, because the source reads the world.
A call never waits: it takes the connections that wait, reads the bytes that came, and writes at most `write` bytes to each connection.
A request that is not all there waits for a later call, and so does the rest of a long answer.
The answer of each request closes its connection, as the head `Connection: close` tells.
A client can close its sending side after its request: the answer still comes.

## A web page

The server refuses a request of a web page with the status 403. Such a request has a header `Origin`.
It also refuses a header `Host` that is not `localhost`, an address of the loopback, or `address`: `inspector_http_is_host`.
With `0.0.0.0` in `address`, each IPv4 address is right. So a remote tool must use the address of the computer, not its name.

## inspector_socket_t

`inspector_socket_t` holds the settings of the socket.

| Field | Content |
| --- | --- |
| `address` | The 4 bytes of the IPv4 address, first byte first. |
| `port` | The port. For 0, `inspector_get_port` tells the port that the system chose. |
| `remote` | `true` takes an address off the loopback. `false` refuses each address whose first byte is not 127. |
| `pad` | Unused. |
| `connections` | The most connections that the server holds at once, from 1. A connection past them stays in the backlog of the listener. |
| `requests` | The most requests that one call of `inspector_serve` answers, from 1. |
| `write` | The most bytes that one call of `inspector_serve` writes to one connection, from 1. The rest of a long answer goes out at later calls. |

The server takes room for each connection: the head and the `bytes` of a request, and the `room` of an answer.

## inspector_server_t

`inspector_server_t` holds the socket that listens, and the state and the rooms of each connection. Its fields are private.

## inspector_listen

`inspector_listen` opens a socket of TCP that listens at the address of `s`, for the inspector `in`.
A refused setting, a lack of memory, or a socket that the system refuses gives null. The reason goes into `why`, which has `INSPECTOR_WHY_MOST` bytes.
The inspector must outlive the server.

## inspector_serve

`inspector_serve` serves the connections once, and gives how many requests it answered. It takes null, and gives 0.
A connection that ends, or whose read or write the system refuses, is closed.

## inspector_get_port

`inspector_get_port` gives the port that the server listens at, or 0 for null.

## inspector_stop

`inspector_stop` closes each connection and the socket, and frees the server. It takes null.

## Messages of the listen

`inspector_listen` writes these reasons into `why`:

- `address <a>.<b>.<c>.<d> is not on the loopback: remote takes it`
- `connections is 0: from 1`
- `requests is 0: from 1`
- `write is 0: from 1`
- `no memory`
- `no socket at <a>.<b>.<c>.<d>:<port>`
