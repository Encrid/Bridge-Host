# The inspector

The question: how does a person or a tool see a running world of Bridge, ask it a query, and change a value?
State: proposed on 2026-12-10. The owner approved an inspector with a query language. *8. Conclusion* gives the choice and the forks.

## 0. Where it sits

A developer debugs a world: which entities there are, what their components hold, which systems run and what they cost.
Bridge gives a host the modules, the profile rows and the usage rows, and no view of an entity: Bridge docs/extern/bridge.h.md, the section bridge_profile.
Each host of Bridge needs this view, and Bridge-Unreal will show it in a panel of the Unreal editor.
A solution gives one protocol that each tool speaks: a panel in the process, a console, or a program on the same machine.
It matters now, since Bridge adds the description of a type to the host seam, and the inspector is its first reader.

## 1. The problem

- The host seam reads no entity and no component.
- A query of Bridge is an array of `bridge_term_t`, with the slot of each type. A person types names, not slots.
- A change of a value must obey the grants of the deployment, as each change of a module does.
- A request that a tool sends must never race a phase of the world.
- A protocol tied to Unreal, or to one transport, serves one host only.

## 2. What is written

The place of each quote comes first.

```text
Bridge docs/decisions/reflection.md, *0. Where it sits*
  "an editor or an inspector that shows each component of an entity"
Bridge docs/decisions/reflection.md, *3. References*
  "A remote protocol, as the one of flecs or of Bevy, is a tool over the same registry. It is not in the core."
Bridge docs/extern/bridge_abi.h.md, *Grants*
  "Bridge checks a grant when a module declares a type, registers a system or an observer, and calls attach or detach."
Bridge docs/extern/bridge.h.md, *The library*
  "Call the functions of one world one at a time: a call starts after the call before it returns."
```

## 3. References

Each path below comes from the research of 2026-12-10, in the rows D3, D4 and Q9 of each ECS.

| Reference | Transport | Framing | The query | A change |
| --- | --- | --- | --- | --- |
| flecs 4.2.0, docs/FlecsRemoteApi.md:17-40 | HTTP, port 27750, in the process | A route for each verb: GET, PUT, DELETE on paths | The Flecs Query Language as text: docs/FlecsQueryLanguage.md:1-12 | PUT of a component as JSON |
| Bevy 0.20, crates/bevy_remote/src/lib.rs:1-9 | HTTP, as an added transport | JSON-RPC 2.0, one endpoint | JSON: `components`, `option`, `has`, `filter` | `world.mutate_components`, `world.insert_components` |
| Unity Entities 1.5, Documentation~/editor-entities-windows.md | The editor only | - | A window of queries | The inspector of the editor |
| Unreal Mass 5.9, the Mass Debugger | The editor only | - | - | Breakpoints on a write |
| EnTT 4.0.0, src/entt/tools/davey.hpp:237-339 | ImGui in the process | - | - | Through `entt::meta` |

What the references teach:

- The 2 that serve other programs use HTTP and JSON. Bevy has one endpoint and names the method in the body.
- The flecs query language is short: `!` for not, `?` for optional, `||` for or, and `[in]` and `[out]` for the access.
- Each value travels as JSON, by the names of its fields, from the reflection.
- Unity and Mass tie the view to their editor, so no other tool reads it.

## 4. The options

| Option | Pros | Cons | In the end |
| --- | --- | --- | --- |
| A. No inspector: each host writes its own | No work here. | Bridge-Unreal and each other host write the same views. | Each host keeps its own views, and no tool works with 2 hosts. |
| B. A C API of views only, in the process | Fast, no text. | A console or a program on the same machine cannot use it. Each host maps it to its own text. | Only a panel in the process sees the world. |
| C. Requests of JSON-RPC 2.0, served by one call in the process, and over HTTP on a socket as an option | One protocol for the panel, the console and a program. Tools such as curl speak it. | A parse of JSON for each request. | One protocol for the panel of Unreal, a console and a program such as curl. |
| D. A route for each verb, as flecs | Each route is short. | More to learn and to write: a route for each view. | The views of C, behind a route for each. |
| E. A binary protocol of its own | Small. | No tool reads it. | A protocol that only the tools of the project read. |

## 5. Overlap

- `bridge_profile`, `bridge_usage`, `bridge_module_usage` and `bridge_list_modules` give 4 of the views. The inspector serves them, and computes none again.
- The description of a type, which Bridge adds to the host seam, gives the fields. The inspector prints a value from them.
- The save prints no text: `docs/decisions/save.md`. Thus the printer of a value is in the inspector alone.
- The terms of a query are those of Bridge. The language only names them, and the match is the one of Bridge.

## 6. The needs

| Need | A | B | C | D | E |
| --- | --- | --- | --- | --- | --- |
| Fast | Partly | Yes | Yes: no cost while no request comes | Yes | Yes |
| Scalable | Partly | Yes | Yes: a page of entities, not the world | Yes | Yes |
| Future-proof | No | Partly | Yes: a new method is a new name | Partly | No |
| Modular | Yes | Yes | Yes: no tie to Unreal or to a transport | Yes | Yes |
| Composable | No | Partly | Yes: each tool speaks it | Yes | No |
| Extensible | Yes | Partly | Yes | Yes | Partly |
| Minimal | No | Partly | Yes: one endpoint, one framing | No: a route for each view | No: a codec of its own |
| Explicit | Partly | Yes | Yes: each error has a code and a message | Yes | Partly |
| Portable | Partly | Yes | Yes | Yes | Yes |
| Deterministic | Partly | Yes | Yes: served between phases | Yes | Yes |
| Control | Yes | Yes | Yes: the socket is a setting, off by default | Yes | Yes |

## 7. Tailor

Option C is the base. A row gives each fork, its choice, and the need behind the choice.

| Fork | Decision | Need |
| --- | --- | --- |
| The protocol | JSON-RPC 2.0. A request names its method and its params. Each method answers a result or an error. | Composable, Explicit |
| The call in the process | `inspector_answer` takes a request and writes the answer into a buffer of the caller. Bridge-Unreal calls it. | Modular |
| The reads of the world | A source of calls that the host gives, with the form of the functions of Bridge. Thus the part links no Bridge, and its cases need no world. | Modular |
| A batch | One error. A tool sends one request at a time. | Minimal |
| A notification | A request with no `id` gets no answer, also for an error, as JSON-RPC 2.0 states. | Explicit |
| The transport | HTTP/1.1 POST on one path, `/`, with `Content-Length`. The part serves no other method or path. | Minimal |
| The socket | A setting of the host: off by default, `127.0.0.1` by default, and a port. An address off the loopback needs `remote`. | Control |
| When it serves | The host calls `inspector_serve` between 2 phases. A request never runs during a phase. The call never waits, answers at most `requests`, and writes at most `write` bytes to a connection. | Deterministic, Fast |
| The server | In its own archive, `inspector_serve.a`, over the sockets of mosl. `inspector.a` stays free of the system. | Modular |
| The views | `world.types`, `world.type`, `world.entities`, `world.entity`, `world.value`, `world.query`, `world.systems`, `world.observers`, `world.system`, `world.profile`, `world.usage`, `world.modules`, `world.messages`. | Explicit |
| A page | Each list takes `from` and `most`, and answers `next`. A setting bounds the bytes of an answer. | Scalable, Control |
| A value | A JSON object by field name. An enum gives the name of its constant, a bitmask the list of its names, a text its string. | Explicit |
| A float | 9 digits for a `float`, 17 for a `double`. The text reads back to the same bits. | Deterministic |
| A reference | Its id as a number, also when the entity is dead. | Explicit |
| The room of the descriptions | A setting, `describe`, bounds the bytes of the descriptions that one answer holds at once. | Control |
| A toggle | The component gives `on`, and its value also when it is off. | Explicit |
| A bad description | The inspector checks each offset of a description against its size, and refuses the call. A source never makes it read outside. | Deterministic |
| A change | `world.send`, `world.set`, `world.attach`, `world.detach`, `world.spawn`, `world.destroy` and `world.switch`. They write as a module that the host names: `identity` of the config, and Bridge checks its grants. Bridge applies them at once, between 2 phases. | Modular |
| Read only | A setting. With it on, each method of a change answers an error. It is on by default: a config with no `identity`. The host gives `identity` from `[inspector] identity`, which is unset by default. | Control |
| The text of a query | *The query language*. It compiles to `bridge_term_t`, and a call of the caller gives the slot of each name. | Minimal |

### The query language

The language follows the flecs query language, so a developer learns nothing new for the same meaning.
A query is a list of terms, with a comma between 2 terms.

| Text | Term |
| --- | --- |
| `game:Body` | `BRIDGE_AND`, `BRIDGE_READ` |
| `[in] game:Body` | `BRIDGE_AND`, `BRIDGE_READ` |
| `[out] game:Body` or `[inout] game:Body` | `BRIDGE_AND`, `BRIDGE_WRITE` |
| `!game:Body` | `BRIDGE_NOT` |
| `?game:Body` | `BRIDGE_OPTIONAL` |
| `~game:Body` | `BRIDGE_CHANGED` |
| `game:A \|\| game:B` | `BRIDGE_OR`, one group |
| `game:Owner(up 0)` | `BRIDGE_TARGET_AND`, with `field` 0 |
| `!game:Owner(up 0)` | `BRIDGE_TARGET_NOT`, with `field` 0 |

A name has 1 to 127 characters: letters, digits, `_`, `:` and `.`.
Each fault of the text gives its place and its reason, for example `1:7: no name after '!'`.
flecs writes no change in its language, so `~` is one sign as `!` and `?`. Bevy names the same filter `Changed<T>`.
A target takes the word `up` of flecs, and the number of the reference, as Bridge counts them.

### What Bridge must give

The views of the types and of the entities read the host API of Bridge: `bridge_describe` and the reads of the storage.
`world.query` reads `bridge_match`, which Bridge gives from v0.16.0. The match follows the rules of a system, so the inspector keeps no copy of them.

`bridge_write` and `bridge_spawn` write as a module: the 6 methods of a change use them. `bridge_read_messages` reads the messages for `world.messages`.
`bridge_list_systems`, `bridge_system_terms` and `bridge_system_after` give the systems, the observers and their order.

## 8. Conclusion

Option C is chosen, as *7. Tailor* shapes it. JSON-RPC 2.0 is served in the process, and over HTTP as an option. A query language compiles to the terms of Bridge.

| Option | Rejected because | It comes back if |
| --- | --- | --- |
| A | Each host writes the same views. | Never: the owner approved an inspector. |
| B | A console or another program cannot use it. | A profile of the panel of Unreal shows that the parse of JSON costs too much. Then the views also come as C calls. |
| D | A route for each view: more to learn. | A tool needs a cache of HTTP on each view. |
| E | No tool reads it. | Never: JSON serves each tool. |

### What each reference teaches, and the answer

| Reference | What it does | Here | It comes back if |
| --- | --- | --- | --- |
| flecs | HTTP in the process, on port 27750 | In: the socket is a setting of the host, off by default, on `127.0.0.1` and a port of the deployment. | - |
| flecs | A route for each verb: GET, PUT and DELETE on paths | Out: option D. | The condition of D. |
| flecs | The Flecs Query Language as text | In: *The query language* follows it. | - |
| flecs | PUT of a component as JSON | In: `world.set` and `world.attach` take a value as JSON. | - |
| Bevy | HTTP as an added transport | In: `inspector_answer` serves in the process, and the socket is an option. | - |
| Bevy | JSON-RPC 2.0 on one endpoint | In. | - |
| Bevy | A query as JSON: `components`, `option`, `has` and `filter` | Out: a query is a text that a person types. | A tool builds its queries by program, and the text costs it more than an array. Then `world.query` also takes the terms as JSON. |
| Bevy | `world.mutate_components` and `world.insert_components` | In: `world.set` and `world.attach`. | - |
| Mass | The editor only | Out: the protocol serves each tool. | Never: a view tied to one editor serves one host. |
| Mass | Breakpoints on a write | Out: Bridge gives no hook on a write of a column. | Bridge gives a trace of each write of a column. Then a method of the inspector sets a break on a type. |
