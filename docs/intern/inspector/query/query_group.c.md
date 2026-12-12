# src/inspector/query/query_group.c

This file joins terms with `||` into one group of `BRIDGE_OR`.

## A group

The term before `||` and the term after it become members of `BRIDGE_OR`. Another `||` adds one more member to the group.
A member is a plain name, with its access: no `!`, `?`, `~` and no target. A comma ends the group.
A group has 2 members at least, since `||` needs a term after it.
The column of the fault of a member is the start of its operator, after its access.

## Functions

| Function | Result |
| --- | --- |
| `fail_member(r)` | Writes the fault of a member that is not plain, at the start of the last term. Gives true. |
| `query_is_join(r)` | Tells if `||` comes next. |
| `query_join(r)` | Reads `||` and the next term, and makes both members of the group. Gives true for a fault. |
