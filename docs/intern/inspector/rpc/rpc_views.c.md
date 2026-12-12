# src/inspector/rpc/rpc_views.c

This file gives the methods of the modules and of the profile, and finds a method by its name.

## A list

1. The method reads the page first. Thus a wrong page calls no function of the source.
2. It calls the source once, with the room for `rows_most` rows.
3. `rpc_put_rows` writes the page of rows.

## Functions

| Function | Result |
| --- | --- |
| `put_module(w, row, first)` | Writes the identity and the state of one module. |
| `run_modules(call)` | Writes `world.modules`. |
| `put_profile_row(w, row, first)` | Writes the name, the calls and the nanoseconds of one row of the profile. |
| `run_profile(call)` | Writes `world.profile`. |
| `rpc_find_method(call)` | Gives the method of the modules, the profile or the usage whose name the request gives. Else it asks `world_find_method`. A method whose call of the source is null is not found. |
