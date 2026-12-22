# src/inspector/world/world_watch.c

This file serves `world.watch`: the tick of the world, and what changed since a tick.

## Functions

| Function | Result |
| --- | --- |
| `get_since(call, from, since, tick)` | Reads `since`, a whole number of 32 bits. A later page also reads `tick`, the tick of the first page. |
| `take_changes(call, since)` | Reads the changes into the rows. Gives the count of the changes. A refused read gives its error. The source cannot skip the changes of the pages before, so a count past the rows is refused. |
| `put_change(wd, c, first)` | Sets `used` back to 0, then reads the description of the type. Thus each change takes the room of one description. Writes the table of the change, and the name of its type, or null for the rows of the table. |
| `take_since(call, page, tick)` | Reads the page, the tick of the source, `since`, the tick of a later page and the changes. A tick of a later page past the tick of the source is refused. Gives the count of the changes, or the code of the first error. |
| `world_run_watch(call)` | Writes the tick, then each change of the page. |

The tick comes first. A request runs between 2 phases, so no change comes between the read of the tick and the read of the changes.

A later page gives back the tick of the first page, not the tick of the source. It reads the tick of the source only to refuse a later tick.
If each page read the tick again, a tool that keeps the tick of the last page would skip a change between the pages.

`watch 1 64` of `inspector-unit` tests this rule over 64 seeds: `tests/inspector/watch_rule.c`.

The test archive `inspector-cut` builds this file with `INSPECTOR_CUT_PAGE_TICK`. Then each page gives the tick of the source, as before the fix. The false variant of the rule runs on that archive.
Each seed makes random tables, rows and pages, and changes the world at random points between the pages.
A change that no later answer shows is a miss: the test writes the seed, the table, the tick and the page.
`again` gives the tick of the world at each page, as each page read it again before, and must miss a change.
