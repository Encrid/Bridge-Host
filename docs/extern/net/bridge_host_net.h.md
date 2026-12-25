# include/net/bridge_host_net.h

This header gives lockstep: 2 peers or more run the same steps of one world, with the same inputs.
A host links `net.a`, and gives a transport for the datagrams. The part reads no clock, and opens no socket.

## The model

Each peer gives one input of `input_bytes` bytes for each step. The input that a peer gives first is for step `input_delay`.
Steps 0 to `input_delay - 1` have an input of zero bytes for each peer.
A peer runs a step only with the inputs of all the peers for it. Thus each peer runs the same inputs in the same order.

After each step that `check_every` divides, the host gives a checksum of its world. The peers send their sums, and compare them.
2 different sums for one step are a desync. Then each call of the lockstep answers `NET_DESYNC`.

The transport can lose a datagram, give it twice, or give it after a later one. Each datagram repeats each record that the peer did not ack, as far as `mtu` lets it.
Thus a lost datagram costs no wait of its own, and the part never asks again.

## The topologies

| `topology` | Who sends to whom |
| --- | --- |
| `NET_MESH` | Each peer sends its own records to each other peer. |
| `NET_RELAY` | Each peer sends its own records to the peer `relay`. The relay sends the records of each peer to each other peer. |

A relay serves peers that cannot reach each other. It keeps each record until each peer that gets it acked it.

## NET_PEERS_MOST

`NET_PEERS_MOST`, 64, is the most peers of one lockstep.

## NET_WHY_MOST

`NET_WHY_MOST`, 160, is the bytes of the room for the reason of a refusal, with its zero at the end.

## NET_MTU_MOST

`NET_MTU_MOST`, 65507, is the largest `mtu`: the most bytes of a datagram of UDP over IPv4.

## The results

| Value | Meaning |
| --- | --- |
| `0` | The call did its work. |
| `NET_WAIT`, 1 | The call cannot do its work yet. Pump, and call again. |
| `NET_REFUSED`, -1 | The call is not allowed now, or the transport failed. |
| `NET_DESYNC`, -2 | A desync stopped the lockstep. |

## net_topology

`enum net_topology` holds `NET_MESH`, 1, and `NET_RELAY`, 2.

## net_transport_t

`net_transport_t` holds the calls of the transport of the host.

| Field | Content |
| --- | --- |
| `send` | Gets `ud`, the number of a peer, the bytes of a datagram and their count. Gives a negative value when the transport failed. A datagram that the transport loses is no failure. |
| `receive` | Gets `ud`, a place for the number of the peer that sent, a room and its size. Gives the count of the bytes of one datagram, 0 when none waits, or a negative value when the transport failed. |
| `ud` | The value that each call gets. |

The transport tells the number of the sender from its own address book. The part checks that the datagram names the same sender.

## net_lockstep_config_t

`net_lockstep_config_t` holds the settings of one peer.

| Field | Content |
| --- | --- |
| `peers` | The count of the peers, from 2 to `NET_PEERS_MOST`. The set is fixed for a game. |
| `me` | The number of this peer, from 0. |
| `input_bytes` | The bytes of one input, from 1. |
| `input_delay` | The steps between the step of an input and the step that applies it. |
| `window` | The most steps of inputs that a peer keeps for each peer. It must be above `input_delay`. |
| `check_every` | The steps between 2 checks, from 1. Step 0 is checked. |
| `mtu` | The most bytes of a datagram. *Messages* tells the smallest. |
| `topology` | `NET_MESH` or `NET_RELAY`. |
| `pad` | Unused. |
| `relay` | The number of the relay peer. Only `NET_RELAY` reads it. |

The peers of one game must have the same config, except `me`.

## net_desync_t

`net_desync_t` tells the first desync that this peer found.

| Field | Content |
| --- | --- |
| `step` | The step whose sums differ. |
| `mine` | The sum of this peer. |
| `theirs` | The sum of the other peer. |
| `peer` | The number of the other peer. |
| `pad` | Unused. |

## net_counts_t

`net_counts_t` holds the counts of the datagrams of this peer.

| Field | Content |
| --- | --- |
| `sent` | The datagrams that this peer sent. |
| `received` | The datagrams that this peer took. |
| `dropped` | The datagrams that this peer refused: *A bad datagram*. |
| `bytes` | The bytes that this peer sent. |

## net_lockstep_open

`net_lockstep_open` checks the config, and gives a lockstep that uses `t`. It copies `c` and `t`.
It gives null for a config that it refuses, or when no memory is left. Then `why`, a room of `NET_WHY_MOST` bytes, holds the reason.
The memory is fixed at the open: `window` inputs and `window / check_every + 2` sums for each peer, and one datagram of `mtu` bytes.

No count passes 4294967295.
A peer never takes more than 4294967295 inputs, thus a lockstep ends at that count.

## net_lockstep_input

`net_lockstep_input` takes the `input_bytes` bytes of the next input of this peer.
It gives 0, or `NET_WAIT` when the peer holds `window` inputs that it still needs. Then pump, step, and call again.

## net_lockstep_pump

`net_lockstep_pump` reads at most 256 datagrams from the transport, then sends one datagram to each peer that it talks to.
A datagram carries the acks of this peer, then the records that the other peer lacks: the sums first, then the inputs.
The first peer whose records go in turns at each pump, so no peer waits behind the others when `mtu` is small.
The pump sends at each call, also with no record, so the acks reach the other peers.
It gives `NET_REFUSED` when the transport failed, after it tried each peer.

## net_lockstep_step

`net_lockstep_step` gives the next step: its number in `*step`, and the input of each peer in `inputs`, `peers * input_bytes` bytes in the order of the peers.
It gives `NET_WAIT` when an input of a peer is not there yet, or when the check of the last step is missing.

## net_lockstep_check

`net_lockstep_check` takes the checksum of the world after the last step. Call it after each step whose number `check_every` divides.
It gives `NET_REFUSED` when no check is due, and `NET_WAIT` when no room is left for the sum. Then pump, and call again.
The part compares the sums when it holds both. Thus a peer learns of a desync some steps after it.

## net_lockstep_get_desync

`net_lockstep_get_desync` gives 1 and writes `*d` after a desync, or gives 0.

## net_lockstep_get_counts

`net_lockstep_get_counts` writes the counts of the datagrams into `*c`.

## net_lockstep_close

`net_lockstep_close` frees the lockstep. It takes null.

## The datagram

Each number is little endian.

| Bytes | Content |
| --- | --- |
| 2 | The magic, `BH`. |
| 1 | The version, 1. |
| 1 | The kind, 1 for lockstep. |
| 2 | The number of the sender. |
| 2 | The count of the peers. |
| 8 each | The acks, one for each peer whose records the receiver sends to the sender, in the order of the peers. An ack holds the count of the inputs and of the sums that the sender holds. |
| 2 | The count of the blocks. |
| Each block | 2 bytes: the peer of the records. 1 byte: the stream, 0 for the inputs or 1 for the sums. 1 byte unused. 4 bytes: the index of the first record. 2 bytes: the count. Then the records. |

A record of a sum has 8 bytes.

## A bad datagram

The part drops a datagram, whole, and counts it in `dropped`, when one of these is true:

- The head is short, or its magic, version, kind or count of peers differs.
- The sender in the datagram is not the sender that the transport gave, is this peer, or is no peer.
- The acks or a block run past the end, or a byte follows the last block.
- A block holds a stream that is not known, or records that the sender does not send to this peer.

An ack above the records of this peer is not taken. A record after a gap is not taken: a later datagram repeats it.

## Messages

`net_lockstep_open` writes these reasons into `why`:

- `peers is <n>: from 2 to 64`
- `me is <n>, and the last peer is <n>`
- `input_bytes is 0: from 1`
- `window is <n>, and it must be above input_delay, <n>`
- `topology is <n>: NET_MESH or NET_RELAY`
- `relay is <n>, and the last peer is <n>`
- `check_every is 0: from 1`
- `mtu is <n>: from <need>, for <n> peers with inputs of <n> bytes, to 65507`. The need is 20 bytes, 8 for each peer after the first, and the larger of `input_bytes` and 8.
- `no memory for the lockstep`
- `no memory for <part>`, where `<part>` is `the streams`, `the acks`, `the datagram`, `the inputs of a peer` or `the sums of a peer`
