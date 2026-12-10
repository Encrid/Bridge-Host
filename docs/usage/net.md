# BL-Bridge-Host-Net

The library that runs one world of Bridge on 2 machines or more.

## Background

A game with players on more than one machine must give each machine the same world.
This library holds that work for each host of Bridge, over a transport that the host gives.
`docs/decisions/net.md` tells the 2 models, lockstep and replication from a server, and why the part has this form.
This release gives lockstep: the stream of the inputs, the step, and the check of each state.

## Install

Each release of the part `net` holds the archive `net.a` and the header `bridge_host_net.h` for each target.
`BL-Bridge-Host-Net.zip` has one folder for each target, and the release lists the digest of the zip in `sha256.txt`.
The header needs no header of Bridge. The library calls no function of Bridge or of mosl.

## Usage

1. Give `net_lockstep_open` a config and a transport. The transport sends a datagram to a peer, and receives one.
2. At each frame, call `net_lockstep_pump`. It reads each datagram that came, and sends what each peer lacks.
3. Give the input of the next step with `net_lockstep_input`.
4. Call `net_lockstep_step`. It gives the number of the step and the input of each peer, or `NET_WAIT`.
5. Write the inputs into the world, and run its phases.
6. After a step that `check_every` divides, give the checksum of the world with `net_lockstep_check`.

`docs/extern/net/bridge_host_net.h.md` tells each type, each function and the format of a datagram.
