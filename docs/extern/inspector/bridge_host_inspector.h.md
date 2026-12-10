# include/inspector/bridge_host_inspector.h

This header gives the query language of the inspector: a text that compiles to the terms of a query of Bridge.
A host, a console or a module links `inspector.a`, and gives the slot of each name.

## The query language

The terms of a query come one after the other, and a comma separates each pair. A space or a tab can come before and after each part.
Each term is an optional access, an optional operator, and the name of a type:

| Part | Text | Field of `bridge_term_t` |
| --- | --- | --- |
| Access | none, `[in]` | `access` is `BRIDGE_READ`. |
| Access | `[out]` or `[inout]` | `access` is `BRIDGE_WRITE`. |
| Operator | none | `oper` is `BRIDGE_AND`. |
| Operator | `!` | `oper` is `BRIDGE_NOT`. |
| Operator | `?` | `oper` is `BRIDGE_OPTIONAL`. |
| Name | `game:Body` | `slot` is what `find` gives for the name. |

The symbols are those of the flecs query language, so `[out] game:Body, !game:Tag` has the same meaning there.
A name ends at the first character that cannot be in a name: `docs/intern/inspector/query/query_name.c.md`. Thus it can hold `:`, `-`, `.` and `_`.
The terms keep the order of the text.

## INSPECTOR_NO_SLOT

`INSPECTOR_NO_SLOT`, `UINT32_MAX`, is what `find` gives for a name that is no type.

## INSPECTOR_NAME_MOST

`INSPECTOR_NAME_MOST` is 127: the most characters of a name, as `BRIDGE_IDENTITY_MOST` of Bridge.

## INSPECTOR_FAULT_MOST

`INSPECTOR_FAULT_MOST` is 192: the bytes of the text of a fault, with its zero at the end.

## inspector_names_t

`inspector_names_t` finds the slot of a name.

| Field | Content |
| --- | --- |
| `find` | Gets `ud`, the first byte of a name and its length. Gives the slot of the type, or `INSPECTOR_NO_SLOT`. The name has no zero at its end. |
| `ud` | The value that `find` gets. |

A module gives the slots that `declare` gave it. A host gives the index of the type in its world.

## inspector_fault_t

`inspector_fault_t` tells why a text is no query.

| Field | Content |
| --- | --- |
| `column` | The place of the fault in the text, from 1. |
| `text` | The message, with the column first. *Messages* quotes each one. |

## inspector_query_t

`inspector_query_t` holds what `inspector_compile` reads and what it writes.

| Field | Content |
| --- | --- |
| `names` | The finder of the slots. |
| `terms` | The room for the terms. |
| `most` | How many terms `terms` holds. |
| `count` | Written: how many terms the call wrote. |
| `fault` | Written: the fault of the text. Its `column` is 0 when the text is a query. |

## inspector_compile

`inspector_compile` reads `text`, a text with a zero at its end, and writes its terms into `q->terms`.
It gives 0 when the whole text is a query. Else it gives 1, and `q->fault` tells the first fault.
After a fault, `q->count` tells the terms before it, which the call wrote. The call reads no byte after the zero.

## Messages

`inspector_compile` writes these texts into `q->fault.text`:

- `<column>: no name of a type`: an empty text, a comma at the end, or an operator with no name.
- `<column>: a name has <most> characters at most`: a name longer than `INSPECTOR_NAME_MOST`.
- `<column>: no type '<name>'`: `find` gave `INSPECTOR_NO_SLOT`.
- `<column>: '<character>' after a term: write ',' between 2 terms`: 2 terms with no comma, or a character that ends no term.
- `<column>: a term of '!' only reads`: `[out]` or `[inout]` before `!`.
- `<column>: no ']' after the access`: a `[` with no `]` after it.
- `<column>: the access '<word>' is not in, out or inout`.
- `<column>: more than <most> terms`: the text holds more terms than `most`.
