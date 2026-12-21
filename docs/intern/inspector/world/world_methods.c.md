# src/inspector/world/world_methods.c

This file finds a method of the world by its name.

## Functions

| Function | Result |
| --- | --- |
| `all_of(calls, count)` | Tells if each call is there, with no branch for each. |
| `can_read(s)` | Tells if the source gives each of the 7 calls that read the types and the storage. |
| `can_message(s, send)` | Tells if the source gives the calls of `world.send`, or those of `world.messages`. |
| `can_watch(s)` | Tells if the source gives the 4 calls of `world.watch`: `count_types`, `describe`, `read_tick` and `read_changes`. |
| `world_find_method(call, method)` | Gives the method of the world whose name is the token `method`. Else it asks `world_find_systems`. A method whose calls the source lacks is not found. `world.messages` needs `count_types`, `describe` and `read_messages`. `world.send` needs `count_types`, `describe` and `write`. `world.query` needs `match`, `count_types` and `describe`. |
