# src/deployment/content_arrive.c

This file asks whether an arriving module may load.

`may_arrive` gets the rule of the backend: its start rule at the first look, and else its arrive rule.
It loads at once when the rule is `load`, and asks when the rule is `ask`.
`ask_load` prints `? load <identity>, <backend>, <file>`, and `ask` of the `deploy_bridge_t` of the host gives the answer.
`bridge-host` answers with `host_ask`: `docs/intern/host/host_ask.c.md`. With no `ask`, the answer is no.

A refusal prints `not loaded: <file>: <identity>, <backend>, <why>`.
`<why>` is `the answer was not yes` when the answer is not `yes`.
For the rule `leave`, it is `as content.start says` at the first look, and `as content.arrive says` after it.

## The answer

The answer is one whole line: each character up to the line feed, or up to the end of the input.
The module may load only if the line is `yes`, with nothing before it and nothing after it.
The next question reads the next line, and never the rest of a long answer.

## Functions

| Function | Result |
| --- | --- |
| `may_arrive` | Gives true when the module may load under the rule that it gets. |
