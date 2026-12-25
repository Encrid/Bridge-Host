# BL-Bridge-Host-Net

The library that runs one world of Bridge on 2 machines or more.

## Background

A game with players on more than one machine must give each machine the same world.
This library holds that work for each host of Bridge, over a transport that the host gives.

It gives:

- lockstep: the stream of the inputs, the step, and the check of each state;
- the chain: an image of the world for each step, and the join of a new peer from a full image;
- replication: a server that sends the changes of a world, and a client that writes them into its world, with prediction and an optional blend;
- the blocks of replication, which need no world: the quantize, the delta, and the schedule;
- `net_udp`, a transport over UDP for the tests, and for each host with no transport of its own.

## Install

Each release of the part `net` holds the archives `net.a` and `net_udp.a`, and the 5 headers of `include/net`, for each target.
`BL-Bridge-Host-Net.zip` has one folder for each target, and the release lists the digest of the zip in `sha256.txt`.
`net.a` calls no function of Bridge or of mosl. It calls a world only through `net_world_t`, which the host fills with the calls of Bridge.
`net_udp.a` calls the sockets of mosl, so a host that links it also links `os.a` of mosl.

## Usage

### The transport and the world

1. Give each part a transport of 2 calls: one sends, and one receives.
   For UDP, open `net_udp_open`, give each peer its address, set the book with `net_udp_set_book`, and give `net_udp_get_transport`.
2. For the chain, the join and the replication, fill a `net_world_t` with the calls of Bridge. Give the world as `ud`.

### Lockstep

1. Give `net_lockstep_open` a config and a transport.
2. At each frame, call `net_lockstep_pump`. It reads each datagram that came, and sends what each peer lacks.
3. Give the input of the next step with `net_lockstep_input`.
4. Call `net_lockstep_step`. It gives the number of the step and the input of each peer, or `NET_WAIT`.
5. Write the inputs into the world, and run its phases.
6. After a step that `check_every` divides, give the checksum of the world with `net_lockstep_check`.

### The chain and the join

1. Give `net_chain_open` a config and the world. After each step, call `net_chain_keep` with the number of the step.
2. `net_chain_restore` puts the world back to a held step. `net_chain_get_link` gives the image and the checksum of a held step.
3. A peer that joins a game calls `net_join` on a new world, with a full image of the game.

### Replication

1. On the server, open `net_server_open` with the types, the range of ids and the clients.
   After the phases of each step, call `net_server_step` with the number of the step.
2. On each client, give the range of ids to the deployment as a range of the host. Then the spawns of the modules stay out of it.
   Open `net_client_open` with the same types and range.
3. At each frame of the client, call `net_client_pump`. It takes the states of the server, and sends the acks.
4. Call `net_client_apply` to write the states into the world, as the module `identity`. With a chain, it predicts: give each input with `net_client_input`.
5. To smooth the states, set `blend` of the client config, from 0 to below 1. The default, 0, is off. Mark each position field with `blend` 1, and an angle with 2. Mark the first float of a quaternion with 3: `docs/extern/net/bridge_host_net_replication.h.md`, *The blend*. Call `net_client_apply` once a frame, so each moved entity settles. A predicting client, with a chain, gets no blend.

### The blocks of replication

1. Describe the state of each type with a `net_layout_t`, and check it once with `net_layout_check`.
2. For each entity that changed, call `net_delta_encode` against the acked state, into a room of `net_delta_most` bytes.
3. Give each delta to `net_schedule` as a candidate, with its importance and its last send.
4. Send each candidate in the datagram that the schedule gave it. A held candidate waits for the next step.
5. On the client, call `net_delta_decode` on the acked state of the entity.

`docs/extern/net/bridge_host_net.h.md` tells each type, each function and the format of a datagram of lockstep.
`docs/extern/net/bridge_host_net_udp.h.md` tells the transport over UDP.
`docs/extern/net/bridge_host_net_world.h.md` tells the calls of a world.
`docs/extern/net/bridge_host_net_chain.h.md` tells the chain and the join.
`docs/extern/net/bridge_host_net_replication.h.md` tells the server, the client, the blend and each block.
