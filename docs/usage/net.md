# BL-Bridge-Host-Net

The library that runs one world of Bridge on 2 machines or more.

## Background

A game with players on more than one machine must give each machine the same world.
This library holds that work for each host of Bridge, over a transport that the host gives.
`docs/decisions/net.md` tells the 2 models, lockstep and replication from a server, and why the part has this form.
This release gives lockstep: the stream of the inputs, the step, and the check of each state.
It also gives 3 blocks of replication that need no call of Bridge: the quantize, the delta, and the schedule.
It also gives `net_udp`, a transport over UDP for the tests, and for each host with no transport of its own.

## Install

Each release of the part `net` holds the archives `net.a` and `net_udp.a`, and the 3 headers of `include/net`, for each target.
`BL-Bridge-Host-Net.zip` has one folder for each target, and the release lists the digest of the zip in `sha256.txt`.
`net.a` calls no function of Bridge or of mosl. `net_udp.a` calls the sockets of mosl, so a host that links it also links `os.a` of mosl.

## Usage

1. Give `net_lockstep_open` a config and a transport. The transport sends a datagram to a peer, and receives one.
   For UDP, open `net_udp_open`, give each peer its address, set the book with `net_udp_set_book`, and give `net_udp_get_transport`.
2. At each frame, call `net_lockstep_pump`. It reads each datagram that came, and sends what each peer lacks.
3. Give the input of the next step with `net_lockstep_input`.
4. Call `net_lockstep_step`. It gives the number of the step and the input of each peer, or `NET_WAIT`.
5. Write the inputs into the world, and run its phases.
6. After a step that `check_every` divides, give the checksum of the world with `net_lockstep_check`.

`docs/extern/net/bridge_host_net.h.md` tells each type, each function and the format of a datagram.
`docs/extern/net/bridge_host_net_udp.h.md` tells the transport over UDP.

### The blocks of replication

1. Describe the state of each type with a `net_layout_t`, and check it once with `net_layout_check`.
2. For each entity that changed, call `net_delta_encode` against the acked state, into a room of `net_delta_most` bytes.
3. Give each delta to `net_schedule` as a candidate, with the importance of its type and its last send.
4. Send each candidate in the datagram that the schedule gave it. A held candidate waits for the next step.
5. On the client, call `net_delta_decode` on the acked state of the entity.

`docs/extern/net/bridge_host_net_replication.h.md` tells each block.
