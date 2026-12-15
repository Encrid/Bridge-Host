# include/net/bridge_host_net_chain.h

This header gives the chain of images of a world, for a rollback, and the join of a peer.
It lives in `net.a`. It calls a world only through `net_world_t`, so the part needs no link with Bridge.

## The model

The chain keeps one image of the world for each step that the host keeps. A step of the keyframe gets a full image, and each step between 2 keyframes gets a delta.
A delta holds what changed since the link before it, so it costs the work of the step, and not the size of the world.
A restore to a step applies the last full image up to it, then each delta after that image, in order.
The chain keeps the last `history` links only. Each link also keeps the checksum of the world at its take, which the host gives to `net_lockstep_check`.

## NET_HISTORY_MOST

`NET_HISTORY_MOST`, 4096, is the most links of one chain.

## net_world_t

`net_world_t` is the table of the calls of a world. A host of Bridge fills each call with the call of Bridge of the same task.

| Call | Call of Bridge | Result |
| --- | --- | --- |
| `read_tick(ud)` | `bridge_read_tick` | The tick of the world, or -1. |
| `take_image(ud, at, len)` | `bridge_take_image` | The length of a full image. A null `at` asks only the length. -1 if the world refuses. |
| `take_delta(ud, since, at, len)` | `bridge_take_delta` | The length of a delta since the tick `since`, as `take_image` gives it. The world needs `track_changes`. |
| `checksum(ud, out)` | `bridge_checksum` | 0, with the checksum of the state of the world in `out`. -1 if the world refuses. |
| `apply(ud, at, len)` | `bridge_apply_image` | 0 when the world holds the state of the image. Not 0 when the world refuses it. |
| `seed(ud, at, len)` | `bridge_seed_image` | 0 when the world takes the storage ids of the image. Not 0 when the world refuses it. |
| `load(ud)` | `bridge_load` of each module | 0 when each module of the game loaded, in the order of the image. |
| `ud` | The world | The first argument of each call. |

The chain needs `read_tick`, `take_image`, `take_delta`, `checksum` and `apply`. The join needs `seed`, `load` and `apply`.

## net_chain_config_t

`net_chain_config_t` is the config of a chain.

| Field | Content |
| --- | --- |
| `keyframe` | Each step that `keyframe` divides gets a full image. From 1. 1 makes each link a full image. |
| `history` | How many links the chain keeps, from 1 to `NET_HISTORY_MOST`. A restore needs a full image within them. |

## net_link_t

`net_link_t` tells one link of the chain.

| Field | Content |
| --- | --- |
| `at`, `bytes` | The image and its length. The memory belongs to the chain, and holds until the next keep of the same slot. |
| `step` | The step of the host. |
| `sum` | The checksum of the world at the take. |
| `tick` | The tick of the world at the take. |
| `full` | True for a full image, false for a delta. |
| `pad` | Unused. |

## net_chain_open

`net_chain_open` checks the config and the calls, and takes the memory of the links. On a fault it gives null, and writes the reason into `why`, of `NET_WHY_MOST` bytes.

- `the world lacks a call of the chain`
- `keyframe is <n> and history is <n>: each from 1, and history at most 4096`
- `no memory`

## net_chain_keep

`net_chain_keep` takes the image of the world for a step, after the host ran it. It gives 0, or `NET_REFUSED`.
The first step can be any number. Each later step must follow the last link, so a refused keep is kept again at the same step.

The first link is a full image. So is the link of each step that `keyframe` divides, and a link at the tick of the link before it.
Bridge takes a delta only after the tick that it starts from. So a change by a host call at the same tick, as `bridge_set_system`, gets a full image.
Else the link is a delta since the tick of the link before it.
The keep takes the length first, then grows the memory of the slot if it is too small, then takes the image and the checksum.

When the chain holds `history` links, a keep drops the oldest first. A keep is refused when the world refuses a call, when the second take gives another length, or with no memory.

## net_chain_restore

`net_chain_restore` sets the world to the state of a held step, then drops each link after it. It gives 0, or `NET_REFUSED`.
First comes the last keyframe that the chain holds up to the step, then each delta after it, in order. Bridge checks that each delta follows the state of the world.
It is refused for a step that the chain does not hold, and with no full image at or before the step.

When the world refuses an image, the restore stops, and the world keeps the state of the last image that it applied. The chain keeps each link.

The next keep follows the restored step. Each frame that the host runs again moves the tick, so its link is a delta again.

## net_chain_get_link

`net_chain_get_link` writes the link of a held step into `link`, and gives 0. It gives `NET_REFUSED` for a step that the chain does not hold.
A host sends the image of a link to a peer, and gives `sum` to `net_lockstep_check`.

## net_chain_close

`net_chain_close` frees the chain and its images. It takes null.

## net_join

`net_join` makes a new world the copy of a full image, for a peer that joins a game.
It seeds the world with the storage ids of the image, loads the modules, then applies the image. It gives 0, or `NET_REFUSED` with the reason in `why`:

- `the world lacks a call of the join`
- `the seed is refused: the world tells why`
- `the load of the modules failed`
- `the apply is refused: the world tells why`

The world must have no module before the join. A delta is no image to join: Bridge refuses its seed.
