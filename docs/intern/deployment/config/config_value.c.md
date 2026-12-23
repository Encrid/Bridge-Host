# src/deployment/config/config_value.c

This file checks a value against the rule of its key.

## The rules

A check of `manifest_check` takes its rule from `manifest_get_rule` of the library of the part `manifest`.
`RULES` holds one `manifest_rule_t` for each check that only the host has, from `CHECK_ARRIVE`: the allowed kinds, the bounds, the words, and the reason.
`config_check_value` gives the value and the rule to `manifest_check_value`, which gives the reason of the rule when the value is not allowed.
An address must also be text that `config_read_address` reads. An identity must be text with a `:` and an `@`.
`CHECK_GAP` is the check of `failure_gap`: a whole number from 1 to `INT32_MAX`, since the field of Bridge is an `int32_t`, or the word `none`.

The top of the level of a record is `BRIDGE_LEVEL_MOST` of `bridge.h`, as for the level of a module: `docs/intern/manifest/manifest_rules.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `config_read_address(text)` | Reads an IPv4 address of 4 numbers from 0 to 255, each of 1 to 3 digits, with a dot between 2. Gives its bytes in the order that they are written, as a number, or -1. |
| `config_check_value` | Gives null when a value fits its check, else the reason. |
