# src/inspector/query/query_term.c

This file reads one term: its access, its operator, its name and its target.

## The steps

1. A `[` starts the access, which `query_read_access` reads. The default access reads.
2. A `!`, a `?` or a `~` is the operator. The default operator is `BRIDGE_AND`.
3. A term of `BRIDGE_NOT` that writes is refused: a query never writes what its entity does not carry.
4. `query_read_name` reads the name, and finds its slot. Then `query_read_target` reads a target, when a `(` follows.
5. The term goes into the room of the caller, if the room holds one more.

The column of the fault of step 3 and of step 5 is the start of the operator, after the access.

## Functions

| Function | Result |
| --- | --- |
| `read_oper(r, term)` | Reads `!`, `?` or `~` into `oper`, or reads nothing. |
| `add_term(r, term, start)` | Adds the term. Gives true when the room is full. |
| `query_read_term(r)` | Reads one term into the query. Gives true for a fault. |
