# src/inspector/query/query_target.c

This file reads the target of a term: `(up N)` after its name.

## The target

1. A `(` after the name starts a target. A term with no `(` keeps its operator.
2. The operator must be `BRIDGE_AND` or `BRIDGE_NOT`, and the term must read.
3. The nearest term before it that is no target term must be of `BRIDGE_AND`, as Bridge asks.
4. `up`, then a whole number of at most 65535, then `)`. Spaces can come between the parts.

The column of the faults of the steps 2 and 3 is the start of the operator. The other faults give the place of the part.

## Functions

| Function | Result |
| --- | --- |
| `fail_target(r, at, why)` | Writes the fault at `at` with its reason. Gives true. |
| `read_field(r, term)` | Reads `up`, the number and the `)`, and writes the number into `field`. |
| `follows_and(q)` | Tells if the nearest term of the query that is no target term is of `BRIDGE_AND`. |
| `query_read_target(r, term, start)` | Reads a target into the term, and turns its operator into `BRIDGE_TARGET_AND` or `BRIDGE_TARGET_NOT`. Gives true for a fault. |
