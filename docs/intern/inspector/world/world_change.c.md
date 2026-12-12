# src/inspector/world/world_change.c

This file serves `world.attach`, `world.detach` and `world.destroy`, and finds each method that changes the world.

## Functions

| Function | Result |
| --- | --- |
| `world_take_target(wd, id, t)` | Refuses a read-only inspector, then reads the id and the name, and finds the type. Refuses a message, which `world.send` sends. |
| `world_run_attach(call)` | Attaches the value of the params, over zeros. A tag has no value. |
| `world_run_detach(call)` | Detaches the type. |
| `world_run_destroy(call)` | Refuses a read-only inspector, then reads the id, and destroys the entity. |
| `world_find_changes(call, method)` | Gives the method that changes the world of the token `method`, or null. It counts the calls that each one needs with no branch for each call. |
