# src/host/host_placed.c

This file tells if a load or a reload put its module in the world, when Bridge gave 1.

Bridge gives 1 for a refusal, and the old module then stays. It also gives 1 when the last barrier of the call stops the world, and the new module is then in place.
The content must hold a module that is in place. Else nothing unloads it, and no saved file repairs the stopped world.

Bridge makes a new record of the module while the old one is still there, and each record has its own copy of the identity.
So the address of the identity in `bridge_list_modules` is new exactly when the new module is in place.
This is also true for a reload to the same identity.
The code only compares the old address, and never reads it. Bridge takes a list of modules whole or not at all, so the first module tells it for all.

`HOST_UNKNOWN` stands for a list that Bridge or the memory refused. Then the host cannot know, and the result of Bridge stays.

## Functions

| Function | Result |
| --- | --- |
| `host_find_module` | The address of the identity of the module with this name, or 0 when the world has none. `HOST_UNKNOWN` when the list is refused. |
| `host_is_placed` | Gives true when the world has a module of this name at another address than `was`. It gives false when 1 of the 2 lists was refused. |
