# BL-Bridge-Host-Save

The library that saves a world of Bridge, or chosen entities, and loads it again.

## Background

A game keeps its world between 2 runs, and a tool moves entities from one world to another.
To copy entities to another world, save them and load the save there with `SAVE_NEW_IDS`. To move them, also destroy each source. [bridge_host_save.h.md](../extern/save/bridge_host_save.h.md) states why there is no call of its own.
This library holds the format and its checks, so each host of Bridge reads the saves of the others.

## Install

Each release of the part `save` holds the archive `save.a` and the header `bridge_host_save.h` for each target.
The zip `BL-Bridge-Host-Save.zip` holds one folder for each target. The release states the digest of the zip in `sha256.txt`.
The header includes `bridge.h` and `bridge_abi.h` of Bridge for the reads, the writes and the kinds. The library calls no function of Bridge.

## Usage

1. Give a `save_source_t`: the types of the world, their rows, and the items of a list or a text.
   Over Bridge, give its reads to `save_world_open`, and take the source of `save_world_source`.
2. `save_size` tells the bytes of the save. Write it with `save_write` into a buffer of the caller.
3. To load, give a `save_target_t`. It holds the types, a relay, a spawn, an attach of a value with its lists, and a toggle bit.
   Over Bridge, give its writes to `save_world_target`, with the module that the load writes as.
4. Call `save_load` with the bytes, the losses that the load may make, and the mode of the ids.
   A field that a new build drops is a loss. `lost` of the result names each one.

`save_world_open` builds the types from the descriptions of Bridge. A field of the kind keep, clear or cascade takes the id that the load gives its entity: `docs/extern/save/bridge_host_save.h.md`, *save_load*.
`docs/extern/save/bridge_host_save.h.md` tells each type, each message and the format.
