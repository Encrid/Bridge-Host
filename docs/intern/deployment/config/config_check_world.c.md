# src/deployment/config/config_check_world.c

This file checks the world keys, the budget, the backends, and the content keys.

`check_rule` finds the rule of a key of one or two names in a table of rules, and checks the value of the key.
A key that is fixed draws the reason that it is fixed when the world is made, if the local file states it.

`config_check_world` checks `presets`, the budget with `BUDGET_KEYS`, `again` with `check_again`, and the other keys with `WORLD_KEYS`.
`check_again` refuses `again` in the local file. `again` alone must be `{}`, and `again.<name>` takes a whole number from 1.
`config_check_backend` takes a key of three names: `library` is a text, and each other key is a setting of the backend.
`config_check_content` checks `paths`, `ignore`, a `load` flag, and a `start` or `arrive` word. It checks `files` and `depth` with `WORLD_KEYS`.

## Functions

| Function | Result |
| --- | --- |
| `config_check_world` | Checks a world key, or gives the reason it refuses. |
| `check_again` | Checks a key of `again`, or gives the reason it refuses. |
| `config_check_backend` | Checks a backend key. |
| `config_check_content` | Checks a content key. |
