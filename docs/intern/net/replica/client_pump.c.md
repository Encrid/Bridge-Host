# src/net/replica/client_pump.c

This file takes the datagrams of the transport, and sends the acks.

## The acks

The client acks the newest step of each place that it took since the last pump. A full datagram of acks is sent, and the next one opens.

## Functions

| Function | Result |
| --- | --- |
| `receive_all(c)` | Takes each datagram that waits, at most `RECEIVE_MOST`, and drops one from another peer. |
| `flush(c, n)` | Writes the header of `n` acks, and sends them. |
| `send_acks(c)` | Writes the ack of each place, within `mtu`. |
| `net_client_pump(c)` | Takes, then acks. |
| `net_client_get_counts(c, n)` | Gives the counts. |
