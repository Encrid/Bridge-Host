# src/deployment/content_left.c

This file tells what a failed look leaves for the next look.

A look that fails at one content path can already have met files of the paths before it. Each such file keeps its note `found`.
So the next look loads them, also when their bytes are the same.

The look has also taken the notices of the path that failed. So `unread` of its watch makes the next look read the path whole.
A first look that fails is done again. Then `unstarted` of the content makes the next look a first look, whatever kind the host asks.

The files of the failed path have no note `seen`. Another path must not take them as gone, as their modules would then unload.

## Functions

| Function | Result |
| --- | --- |
| `content_take_left` | Gives the count of the files that a look before this one met and did not load. |
| `content_start_look` | Gives the kind of the look: the first look until one has ended with no failure. |
| `content_is_unread` | Tells if a path failed, from the result of its read. |
| `content_is_gone` | Tells if a slot belongs to the path that was read, and that read did not see its file. |
