# include/inspector/bridge_host_inspector.h

This header gives the inspector: requests of JSON-RPC 2.0 about a world, their HTTP framing, and the query language.
A host, a console or a module links `inspector.a`. The query language compiles a text to the terms of a query of Bridge.

## The query language

The terms of a query come one after the other, and a comma separates each pair. A space or a tab can come before and after each part.
Each term is an optional access, an optional operator, the name of a type, and an optional target:

| Part | Text | Field of `bridge_term_t` |
| --- | --- | --- |
| Access | none, `[in]` | `access` is `BRIDGE_READ`. |
| Access | `[out]` or `[inout]` | `access` is `BRIDGE_WRITE`. |
| Operator | none | `oper` is `BRIDGE_AND`. |
| Operator | `!` | `oper` is `BRIDGE_NOT`. |
| Operator | `?` | `oper` is `BRIDGE_OPTIONAL`. |
| Operator | `~` | `oper` is `BRIDGE_CHANGED`: the column changed since the last run. |
| Name | `game:Body` | `slot` is what `find` gives for the name. |
| Target | `(up N)` after the name | `oper` is `BRIDGE_TARGET_AND`, or `BRIDGE_TARGET_NOT` with `!`, and `field` is `N`. |
| Group | `game:A \|\| game:B` | `oper` of each member is `BRIDGE_OR`. |

The symbols are those of the flecs query language, so `[out] game:Body, !game:Tag` has the same meaning there.
A name ends at the first character that cannot be in a name: `docs/intern/inspector/query/query_name.c.md`. Thus it can hold `:`, `-`, `.` and `_`.
The terms keep the order of the text.

A target term tests the entity that reference `N` of the term before it names, from 0, as Bridge counts them. That term must be of `BRIDGE_AND`, and the target term must read.
`\|\|` joins 2 terms or more into one group. A member has no operator and no target, and a comma ends the group.
Bridge checks the rest when a module registers the terms, as its documentation of `bridge_term_t` tells.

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
- `<column>: a member of '||' takes no '!', '?', '~' and no target`: a member of a group that is not a plain name.
- `<column>: a target term follows a term of and`: the nearest term before a target term that is no target term is not of `BRIDGE_AND`, or there is none.
- `<column>: a target term only reads`: `[out]` or `[inout]` before a target term.
- `<column>: a target term takes no '?' or '~'`.
- `<column>: no 'up' after '('`.
- `<column>: the field of a target is a whole number below 65536`.
- `<column>: no ')' after the field`.
- `<column>: no ']' after the access`: a `[` with no `]` after it.
- `<column>: the access '<word>' is not in, out or inout`.
- `<column>: more than <most> terms`: the text holds more terms than `most`.

## The protocol

The inspector answers requests of JSON-RPC 2.0. One request names its `method`, and gives its `params` as an object by name.
`inspector_answer` serves one request in the process. HTTP carries the same requests: *The HTTP framing*.
The inspector reads and writes the world only through `inspector_source_t`. Thus the host chooses when a request runs, between 2 phases.

| Method | Params | Result |
| --- | --- | --- |
| `world.modules` | `from`, `most` | `modules`: an object for each module, with `identity`, `state`, `running` or `stopped`, and `split`, how many slices its split systems run in. |
| `world.profile` | `from`, `most` | `rows`: an object for each row of the profile, with `name`, `calls` and `nanos`. |
| `world.usage` | `from`, `most` | `used` and `most`: the 2 budgets of the world. `modules`: the usage of each module. |
| `world.types` | `from`, `most` | `types`: the head of each type, with its `index`. |
| `world.type` | `name` | The head of the type, then `fields` and `constants`. |
| `world.tables` | `from`, `most` | `tables`: an object for each table with a row, and for each empty table that storage keeps. `table` is its id, `rows` its count of rows, 0 for a kept table, and `types` the name of each type that it holds. |
| `world.entities` | `from`, `most` | `entities`: an object for each entity in a table, with `id` and `table`. |
| `world.entity` | `id` | `id`, `table`, and `components`: the head and the `value` of each component of the entity. |
| `world.value` | `id`, `name` | `id`, the head of the type, and the `value` that the entity carries. A toggle also gives `on`. The id 0 names a singleton. |
| `world.query` | `query`, `from`, `most` | `entities`: the id of each entity that Bridge matches for the terms of the text, first walked first. *A query*. |
| `world.watch` | `since`, `from`, `most`, `tick` | `tick`: the tick of the first page, to give as `since` in the next watch. `changes`: what changed at or after `since`. *The changes*. |
| `world.messages` | `name`, `from`, `most` | `messages`: the value of each message of the type, from the batch of the last call of the world, in the order of the sends. |
| `world.send` | `name`, `value` | `sent`: true. Sends a message of the type, with the value, as the module of `identity` of the config. |
| `world.spawn` | `count` | `ids`: the id of each new entity. `count` is 1 when it is absent, and at most the rows of the config. |
| `world.attach` | `id`, `name`, `value` | `attached`: true. Attaches a component of the type, with the value, to the entity. A tag takes no value. |
| `world.set` | `id`, `name`, `value` | `set`: true. Writes the value over the value of the component that the entity carries. |
| `world.detach` | `id`, `name` | `detached`: true. Detaches the component of the type from the entity. |
| `world.destroy` | `id` | `destroyed`: true. Destroys the entity. |
| `world.systems` | `from`, `most` | `systems`: the head of each system that runs in a phase, and its count of `terms`. |
| `world.observers` | `from`, `most` | `observers`: the head of each observer, and its count of `terms`. |
| `world.system` | `index` | The head of the system or the observer at the index, and `on`. Then `terms`, and `after`: the index of each system that it runs after. |
| `world.switch` | `index`, `on` | `on`: the state that it set. Turns the system or the observer at the index off or on. |

The head of a system gives `index`, its place in the list of Bridge, and `module`, `name`, `phase`, `level`, `slices` and `events`.
`slices` is how many slices the system runs in: the split of its module for a system of `BRIDGE_RUN_SPLIT`, else 1.

`on` is false for a system that `world.switch` turned off. An off system keeps its place in the schedule, and an off observer hears nothing.

An observer has the `phase` null and the `level` 0. A system has no `events`. Each event is `enter`, `attach`, `leave` or `message`.
A term gives `type` by its name, `access`, `read` or `write`, and `oper`. The operator is `and`, `not`, `optional`, `changed`, `or`, `target_and` or `target_not`.

A list gives at most `most` items, from the item `from`. `from` is 0 when it is absent, and `most` is the page of the config.
Each list also gives `count`, the items that the source gave, and `next`, the `from` of the next page, or null after the last page.
A budget and a row of usage hold each field of `bridge_budget_t` and of `bridge_module_usage_row_t`, by name, except `pad`.

The views come only as JSON. Over HTTP, each method of JSON-RPC uses the one path `/`. `world.query` takes a text, not terms as JSON.

| Not used | Why | The condition that brings it back |
| --- | --- | --- |
| A route of HTTP for each view | Each method of JSON-RPC uses the one path `/`, so a client knows one path. | A tool needs an HTTP cache of each view. |
| A C call for each view | The views come only as JSON, so a host and a tool read one form. | A profile of a panel of a host shows that the parse of JSON costs too much. |
| The terms of a query as JSON | A query has one form, the text of the query language. | A tool builds its queries by program, and the text costs it more. |
| A break on a write of a type, as the write breakpoints of Mass | Bridge gives no hook on a write of a column, and a hook on each write costs time in each round. The need is Fast. | Bridge gives a trace of each write of a column. |
| A journal of each structural change, as the journaling of Unity | A record of each change costs time in each round. `bridge_read_changes` and `bridge_take_delta` of Bridge give the changes by tick. The need is Fast. | A tool needs the order of the changes inside one tick. |
| A capture of the commands of each frame, as the command capture of flecs | A copy of each command costs time in each round. The need is Fast. | A tool needs the commands of a frame, and the changes by tick do not give them. |
| A console in the inspector, as the Shell of flecs | A console is a client of the inspector protocol, and a project of its own. The need is Modular. | A console needs a view that the inspector protocol cannot give. |
| A step of the loop by the inspector, as the stepping of Bevy | The host owns the loop and calls one phase at a time. `world.switch` turns a system off and on, so the inspector does not drive the loop. The need is Modular. | A tool must step a host that gives it no control of its loop. |

## A query

`query` is a text of the query language, of 1 to 1023 bytes, with no escape: *inspector_compile*. It holds at most 32 terms.
The inspector compiles it, and gives each type its index, from the descriptions of the source. Then `match` gives the ids, by the rules of a system of the same terms.

A fault of the text gives `INSPECTOR_INVALID_PARAMS`, with the message of *Messages*.
Bridge refuses a term of `~` or a target term, since a query of the host has no run before it and walks no reference. Its sink tells why, and the answer is `INSPECTOR_SOURCE_REFUSED`.

`count` is the count of all the matched entities. The ids of one page come from the first `rows` of the config, so a page that passes them gives `INSPECTOR_LIMIT`.

## The changes

`world.watch` reads `read_tick`, then `read_changes` since the tick `since`, a whole number of 32 bits.
A later page, with `from` above 0, needs `tick`, the tick of the first page, and gives it back. A `tick` past the tick of the world now is refused, with `INSPECTOR_INVALID_PARAMS`.

Each change holds `table` and `type`, in the order of `bridge_read_changes`. A `table` of 0 holds the types outside the tables.
`type` is the name of the type whose column changed. It is null for a change of the rows: a spawn, a move, a destroy or a detach.

A tool keeps `tick` of the first page. It gives it as `tick` in each later page, and as `since` in its next watch.
Thus a change that comes between 2 pages comes again in the next watch. A change can come twice, but the tool loses no change.
The world needs `track_changes`, else the source refuses the changes.

`read_changes`, as `bridge_read_changes`, takes no first item: it writes the changes from the first one.
Thus a page cuts only the changes that fit `rows` of the config. More changes than `rows` give `INSPECTOR_LIMIT`, with their count.

## The types and the values

The head of a type holds `name`, `kind`, `size`, `align` and `storage`, as `bridge_describe` gives them.
`kind` is `struct`, `enum`, `bitmask` or `tag`. `storage` is `table`, `sparse_set`, `toggle`, `direct_indexed` or `singleton`.
A kind or a storage that the inspector does not know gives null.

A field holds `name`, `kind`, `offset`, `count` and `type`, the name of its declared type or null. A constant holds `name` and `value`.
The `kind` of a field is the name of its field kind of Bridge, such as `int32`, `text` or `struct`. The 3 kinds of a reference are `ref_keep`, `ref_clear` and `ref_cascade`.
A field of the kind `list` gives the type of its items in `type`, and their room in the row in `count`. A scalar item has its given name, such as `uint16_t`.

A value follows its description:

| Kind | JSON |
| --- | --- |
| Struct | An object, by field name. |
| Enum | The name of its constant, or its number when no constant has it. |
| Bitmask | An array of the names of its constants, then the number of the bits that no name holds. |
| Tag | `true`. |
| `bool` | `true` or `false`. |
| `char` | A string of 1 byte. An array of `char` is a string up to its first zero. |
| Whole number | The number, with its sign. |
| `float`, `double` | 9 digits, or 17. A value that is not finite gives null. |
| Text | Its string. |
| List | An object of 3 keys. `count` is the count of the items, and `room` how many fit where they lie, in the row or in the heap. `items` is an array of the items, by the rules of their type. |
| Array | An array of the items. |

The entities of `world.entities` come table by table, in the order of `list_tables`. An entity with no table is not in the list.
`world.entity` gives the columns of the table of the entity first, then the cells of the other types. The `table` of an entity with only cells is null.
A component of a toggle also gives `on`, true or false. A reference gives the id of its entity as a number, 0 for none.

## A change

`world.send` and the 5 methods from `world.spawn` to `world.destroy` change the world, as the module of `identity` of the config. Each change is one call of `write` or of `spawn`, so Bridge checks the grants of the module.
`world.switch` changes the run, not the world. A read-only inspector refuses it too.

A message is sent with `world.send` alone: the other changes refuse its type.
An attach, a detach or a destroy of an entity that is not alive changes nothing. Bridge tells it with `BRIDGE_WRITE_SKIPPED`, and the answer is the error `INSPECTOR_SKIPPED`.
A value in a request has the form that a value of an answer has, with these rules:

- A struct is an object, by field name. A field that it does not name is 0. A name that is no field refuses the request.
- An enum is the name of a constant, or a whole number in the range of its size, of either sign.
- A bitmask is an array of the names of its constants and of whole numbers. The inspector joins their bits.
- A whole number is in the range of its kind. A `float` or a `double` is finite in its kind. A `bool` is `true` or `false`.
- A `char` is a string of 1 byte. An array of `char` is a string of at most its count, with no escape. Another array holds at most its count.
- A reference that keeps is the id of an entity. A text, a list, and a reference that clears or cascades take no value.
- Null, and a value that is absent, give zeros.

`world.set` starts from the value that the entity carries, so a field that the value does not name keeps its value. A field that is null keeps it too.
A field of a struct in the value follows the same rule. An array, or a string for an array of `char`, replaces the whole field: each item after its end is 0.
A field that an item of an array does not name is 0 too.

The change takes no tag. It takes no type with a list or a text at any depth, since each one is a handle into the heap of the world.

A value that breaks a rule gives `INSPECTOR_INVALID_PARAMS`: `value does not fit the type`.
The value lies at the top of the room of the descriptions, so it takes room from them: `describe` of the config.
With no `identity` in the config, the inspector is read only, and a change gives `INSPECTOR_NO_METHOD`.

## The rules of a request

- A request with no `id` is a notification. The inspector runs it, and gives no answer, also for an error.
- An `id` is a string, a number or null. The answer repeats its text as the request wrote it.
- A batch, an array of requests, gets one error. Send one request at a time.
- The inspector compares the `method` and the keys byte by byte, with no escape read. For 2 equal keys, the first one counts.
- An answer that does not fit `room` of the config becomes the error `INSPECTOR_LIMIT`.

## The errors

| Constant | Code | When |
| --- | --- | --- |
| `INSPECTOR_PARSE_ERROR` | -32700 | The text is no JSON, or it nests more than 32 levels. |
| `INSPECTOR_INVALID_REQUEST` | -32600 | The JSON is no request: *Messages of the protocol*. |
| `INSPECTOR_NO_METHOD` | -32601 | No method has the name, or the source gives no call for it. |
| `INSPECTOR_INVALID_PARAMS` | -32602 | `params` is no object, or a param is wrong, or the world holds no such type or entity. |
| `INSPECTOR_INTERNAL` | -32603 | The code of JSON-RPC 2.0 for a fault of the server. The inspector gives no such error: a room that is too small gives `INSPECTOR_LIMIT`. |
| `INSPECTOR_SOURCE_REFUSED` | -32000 | A call of the source gave a negative value, or a description that does not hold together. |
| `INSPECTOR_SKIPPED` | -32001 | `write` applied the change, but the entity is not alive, so it changed nothing: `the entity is not alive: Bridge changed nothing`. |
| `INSPECTOR_LIMIT` | -32002 | A request, an answer or a read of the source needs more than a setting of the config gives: `tokens`, `rows`, `bytes`, `room` or `describe`. The message names the setting: *Messages of a limit*. |

The `id` of an error is null when the inspector cannot read it.

## INSPECTOR_WHY_MOST

`INSPECTOR_WHY_MOST`, 160, is the size of `why` of `inspector_open`, with its zero at the end.

## inspector_source_t

`inspector_source_t` holds the calls that read the world. Each one has the form and the results of the function of Bridge with the same name.
A host gives these 23 functions of its world, each through a short wrapper:

- the views of the run: `bridge_list_modules`, `bridge_profile`, `bridge_usage` and `bridge_module_usage`;
- the reads of the world: `bridge_count_types`, `bridge_describe`, `bridge_list_tables`, `bridge_table_types`, `bridge_read_column`, `bridge_read_cells`, `bridge_read_list` and `bridge_read_messages`;
- the changes: `bridge_write` and `bridge_spawn`;
- the systems: `bridge_list_systems`, `bridge_system_terms`, `bridge_system_after`, `bridge_set_system` and `bridge_system_on`;
- the finds: `bridge_match` and `bridge_read_value`;
- the changes of the columns: `bridge_read_tick` and `bridge_read_changes`.

The host part gives them all: `src/host/inspect`.

| Field | Content |
| --- | --- |
| `list_modules` | Writes at most `max` modules into `out`. Gives their count, or a negative value. |
| `profile` | Writes at most `max` rows of the profile. Gives their count, or a negative value. |
| `usage` | Writes the budget in use and the largest budget. Gives 0, or a negative value. |
| `module_usage` | Writes at most `max` rows of the usage of the modules. Gives their count, or a negative value. |
| `count_types` | Gives the count of the types, or a negative value. |
| `describe` | Writes the description of a type, by name or by index, as `bridge_describe`. Gives its size, 0 for no type, or a negative value. |
| `list_tables` | Writes at most `max` tables with their ids. Gives their count, or a negative value. |
| `table_types` | Writes at most `max` types of a table. Gives their count, or a negative value. |
| `read_column` | Writes the column of a type in a table. Gives 1, 0 when the table lacks the type, or -1. |
| `read_cells` | Writes at most `max` cells of a type outside the tables. Gives their count, or a negative value. |
| `read_list` | Finds where the items of a list or text field lie, by `ref`, which names the entity, the type and the head. Gives their count, and writes their room when `room` is not null. Gives -1 when it refuses. |
| `read_messages` | Copies the values of the messages of a type from the batch of the last call, at most `len` bytes. Gives their count, or a negative value. |
| `write` | Applies a list of edits as the module of `identity`, in one barrier. Gives 0, 1 when it refuses, or `BRIDGE_WRITE_SKIPPED` when an edit of an entity that is not alive changed nothing. |
| `spawn` | Spawns `count` entities as the module of `identity`, and writes their ids, as `bridge_spawn`. Gives 0, or 1 when it refuses. |
| `list_systems` | Writes at most `max` rows of the systems and the observers, as `bridge_list_systems`. Gives their count, or a negative value. |
| `system_terms` | Writes at most `max` terms of the system at an index, as `bridge_system_terms`. Gives their count, or a negative value. |
| `system_after` | Writes at most `max` indexes of the systems that the system runs after, as `bridge_system_after`. Gives their count, or a negative value. |
| `match` | Writes at most `max` ids of the entities that a query matches, first walked first, as `bridge_match`. Gives the count of all of them, or -1 when it refuses. |
| `read_value` | Copies the value of a type that an entity carries, as `bridge_read_value`. Gives 1, or `BRIDGE_READ_OFF` for a toggle that is off. Gives 0 when a live entity lacks the type, `BRIDGE_READ_DEAD` for a dead id, or -1. |
| `set_system` | Turns the system at an index off or on, as `bridge_set_system`. Gives 0, or 1 when it refuses. |
| `system_on` | Tells the state of the system at an index, as `bridge_system_on`. Gives 1 for on, 0 for off, or -1. |
| `read_tick` | Gives the tick of the world now, as `bridge_read_tick`, or a negative value. |
| `read_changes` | Writes at most `max` items of what changed at or after `since`, as `bridge_read_changes`. Gives the count of all of them, or a negative value. |
| `ud` | The value that each call gets. |

A null call removes its method: `world.usage` needs both `usage` and `module_usage`.
`world.messages` needs `count_types`, `describe` and `read_messages`. `world.send` needs `count_types`, `describe` and `write`.
`world.attach` and `world.detach` need the 3 calls of `world.send`, and `world.destroy` needs `write`. `world.spawn` needs `spawn`.

`world.set` needs `count_types`, `describe`, `read_value` and `write`. `world.value` needs `count_types`, `describe`, `read_value` and `read_list`.

`world.query` needs `match`, `count_types` and `describe`. `world.watch` needs `count_types`, `describe`, `read_tick` and `read_changes`.
`world.systems` and `world.observers` need `list_systems`. `world.system` needs `list_systems`, `system_terms`, `system_after`, `system_on`, `count_types` and `describe`. `world.switch` needs `list_systems`, `set_system` and `system_on`.

The 5 methods of the types, of the tables and of the entities need each of the 7 calls from `count_types` to `read_list`.
A count larger than `max` gives an error, since the inspector reads no part of a list.

## inspector_config_t

`inspector_config_t` holds the settings of an inspector.

| Field | Content |
| --- | --- |
| `source` | The calls that read the world. The open copies them. |
| `tokens` | The most tokens of JSON in one request, from 16. A string, a number, an object and an array are one token each. |
| `rows` | The most rows that the inspector reads from one call of the source, from 1. |
| `page` | The default and the largest `most` of a list. 0 gives 64. |
| `bytes` | The most bytes of a request. 0 gives 65536. A larger request gets `INSPECTOR_LIMIT`. |
| `room` | The bytes of the room for an answer. 0 gives 65536. |
| `describe` | The bytes of the room for the descriptions of one answer, cut down to a multiple of 8. 0 gives 16384. The messages of `world.messages` and the value of `world.send` take room from it. |
| `identity` | The identity of the running module that each change writes as, or null for an inspector that is read only. The open keeps the pointer. |

## inspector_t

`inspector_t` holds the config, and the rooms for the tokens, the rows, the descriptions and the answer. Its fields are private.

## inspector_open

`inspector_open` checks the config, and takes the memory of the inspector. It takes no other memory after the open.
A refused config, or a lack of memory, gives null. Then `why`, a room of `INSPECTOR_WHY_MOST` bytes, holds the reason.

## inspector_answer

`inspector_answer` reads one request of `len` bytes, writes the answer into the room of the inspector, and points `*answer` at it.
It gives the size of the answer. It gives 0 for a notification, and for an error larger than the room. The answer has no zero at its end.
The next call of `inspector_answer` writes over the answer.
Call it between 2 phases of the world, since the calls of the source read the world.

## inspector_close

`inspector_close` frees the inspector. It takes null.

## The HTTP framing

A tool sends a request as the body of an HTTP/1.1 `POST` to the path `/`, with a `Content-Length`.
The host reads the bytes from its socket, and gives them to `inspector_http_read` until it gives 0 or -1.
Then it gives the body to `inspector_answer`, and sends the head of `inspector_http_write_head` and the answer.
Give `bytes` of the config as `body_most`, so a body that the inspector refuses never fills the buffer of the host.
After a refusal, the host sends the head of the status with no body. The inspector serves no other method and no other path.

## INSPECTOR_HEAD_MOST

`INSPECTOR_HEAD_MOST`, 8192, is the most bytes of the head of a request, with its blank line.

## INSPECTOR_HTTP_MORE

`INSPECTOR_HTTP_MORE`, 1, is what `inspector_http_read` gives while the request is not all there.

## inspector_http_t

`inspector_http_t` tells where the body of a request is.

| Field | Content |
| --- | --- |
| `body` | The place of the first byte of the body. |
| `body_len` | The bytes of the body. |
| `status` | 200 for a request that the host can serve, else the status of the refusal. 0 while the request is not all there. |
| `pad` | Unused. |

## inspector_http_read

`inspector_http_read` reads the first `len` bytes that a connection gave. It gives 0, `INSPECTOR_HTTP_MORE`, or -1, and writes `*h`.

| Status | When |
| --- | --- |
| 405 | The method is not `POST`. The method and the version are case-sensitive. |
| 403 | The head has a header `Origin`. |
| 404 | The path is not `/`. |
| 400 | The version is not `HTTP/1.0` or `HTTP/1.1`. |
| 411 | No header `Content-Length`, in any case, holds a whole number of at most 18 digits. |
| 413 | The length is larger than `body_most`. |
| 431 | The first `INSPECTOR_HEAD_MOST` bytes hold no blank line. |

The browser adds `Origin` to each `POST` of a web page. So a page cannot change the world of a player who only opens it.

## inspector_http_is_host

`inspector_http_is_host` tells if the head of a request names the server. It reads the first `len` bytes of the request, and no byte after them.
Each header `Host` must hold one of these values, with or without a port:

- `localhost`, in any case,
- an IPv4 address, such as `127.0.0.1`.

A head with no `Host` is right. A host with its own socket calls this function after a read that gives 0, with `body` as `len`. For false, it answers with the status 403.
Without this check, a site can give its own name the address of the inspector, and its page can then read the world. An address gives a site no such way.

## inspector_http_write_head

`inspector_http_write_head` writes the head of an answer: the status and its reason, the type `application/json`, the length, and `Connection: close`.
It gives the bytes of the head, or 0 when the head does not fit `cap`. The head has a zero after it.
Each line of the head ends with a carriage return, written `\r` here, and a line feed:

```text
HTTP/1.1 <status> <reason>\r
Content-Type: application/json\r
Content-Length: <length>\r
Connection: close\r
\r
```

## Messages of the open

`inspector_open` writes these reasons into `why`:

- `source is null`
- `tokens is <n>: from 16`
- `rows is 0: from 1`
- `no memory`

## Messages of the protocol

`inspector_answer` writes these texts into the `message` of an error. *Messages of a limit* gives the others.

- `the request is not JSON, or it nests more than 32 levels`
- `a batch is not served: send one request at a time`
- `a request is a JSON object`
- `id is a string, a number or null`
- `jsonrpc is "2.0"`
- `method is a string`
- `method not found`
- `params is an object`
- `from is a whole number`
- `most is a whole number, from 1 to the page of the inspector`
- `the source refused the list of the modules`, `the source refused the profile`, `the source refused the usage`
- `name is a string of 1 to 127 bytes, with no escape`
- `id is a whole number of 64 bits`
- `the world holds no type of this name`
- `the world shows no entity with this id`
- `query is a string of 1 to 1023 bytes, with no escape`
- `Bridge refused the query: its sink tells why`
- each message of *Messages*, for a fault of the text of a query
- `the source refused the count of the types`
- `the source refused a description, or gave a bad one`
- `a type nests more than 8 types deep`
- `the source refused the list of the tables`
- `the source refused to list the types of a table`
- `the source refused a column of the table`
- `since is a whole number of 32 bits`
- `tick is a whole number of 32 bits: the tick of the first page`
- `the source refused the tick of the world`
- `the source refused the changes: track_changes is off, or it cannot read`
- `the source refused to list the cells of a type`
- `the source refused a text`
- `the source refused a list`
- `the type is no message`
- `the source refused the messages`
- `the source changed while it was read`
- `the inspector is read only: the host names no module`
- `value does not fit the type`
- `Bridge refused the send: its sink tells why`
- `count is a whole number, from 1 to the rows of the inspector`
- `Bridge refused the spawn: its sink tells why`
- `the type is a message: send it with world.send`
- `Bridge refused the change: its sink tells why`
- `the entity is not alive: Bridge changed nothing`
- `world.set takes no type with a list or a text`
- `a tag holds no value: attach it with world.attach`
- `the entity does not carry the type`
- `the entity is not alive`
- `the source refused the read of the value`
- `the type is a message: read it with world.messages`
- `the source refused the list of the systems`
- `index is a whole number of 32 bits`
- `the world holds no system at this index`
- `on is true or false`
- `Bridge refused the switch of the system: its sink tells why`
- `the source refused the state of the system`
- `the source refused the terms of the system`
- `the source gave a term of no known access or operator`
- `the source refused the systems before the system`

## Messages of a limit

A limit gives `INSPECTOR_LIMIT`, with one of 2 messages:

- `<what> are <count>, past the <most> of [inspector] <setting>`: the inspector knows the count that it needs.
- `<what> pass the <most> of [inspector] <setting>`: the inspector stops at the limit, so it does not know the count.

`<most>` is the value of the setting in the config, and `[inspector] <setting>` is its key in a config of Bridge-Host: `docs/usage/host.md`.
A larger value of the setting lets the request pass.

| `<what>` | `<setting>` | Where |
| --- | --- | --- |
| `the bytes of the request` | `bytes` | Each request. |
| `the tokens of the request` | `tokens` | Each request. |
| `the bytes of the answer` | `room` | Each answer. |
| `the items of the list` | `rows` | `world.modules`, `world.profile` and `world.usage`. |
| `the tables` | `rows` | `world.tables`, `world.entities` and `world.entity`. |
| `the types of a table` | `rows` | `world.tables` and `world.entity`. |
| `the cells of a type` | `rows` | `world.entity`. |
| `the ids up to the end of the page` | `rows` | `world.query`. |
| `the changes` | `rows` | `world.watch`. |
| `the systems` | `rows` | `world.systems`, `world.observers`, `world.system` and `world.switch`. |
| `the terms of the system` | `rows` | `world.system`. |
| `the systems before the system` | `rows` | `world.system`. |
| `the bytes of the descriptions and the values` | `describe` | Each method that reads a description, and the values of `world.messages`, `world.send` and `world.set`. |
