# src/inspector/world/world_messages.c

This file serves `world.messages`.

## The room

The values of the messages lie at the end of the room for the descriptions: `world_take_top` takes them. The descriptions that the call reads stay below them. The call gives the room back at its end.

## Functions

| Function | Result |
| --- | --- |
| `put_page(wd, t, values, page)` | Writes a page of the values, and the index of the next page. |
| `put_messages(wd, t, page)` | Reads the count of the messages, then their values, and writes a page of them. A count that differs between the 2 reads is refused. |
| `world_run_messages(call)` | Reads the page and the name, then writes the messages of the type. |
