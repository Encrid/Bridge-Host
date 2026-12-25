# src/host/host_run.c

This file makes the Bridge world and runs the rounds.

## The run

`make_world` copies the `bridge_config_t` of the `deployment_t`, adds the ABI, the backends, the phases, the order and the ranges, and calls `bridge_create`.
It sets `clock` and `clock_ud` to null, so Bridge reads the clock of the platform. `failure_gap` comes from the deployment.
`run` loops the rounds while each of these holds:

- No call was refused, no module asked for the end, and `os_signal_is_caught` tells of no signal.
- The round limit holds, or `rounds` is 0.
- The run is live, or the last round had work: its look did work, or `say_record` counted a record in `said`.

`run_round` does the first look at the first round, and a look of the notices after it.
It looks with `deploy_content_look`, runs each phase with `run_phase`, and counts the round in `round`.
After each phase it calls `inspector_serve`, which takes null when the socket is off.
Before the first round, `run` opens the inspector with `host_inspect_open`. A refusal ends the run with no round.

`run_phase` of `src/host/host_again.c` runs each phase: `docs/intern/host/host_again.c.md`.

When a round is quiet and `live` is `false`, `run` reads every path whole with a look of `LOOK_ALL`.
If that look did work, the run goes on. A path that fails then refuses the run.

A run of a phase that gives 2 sets `ended`, and the other phases of the round still run.
After the loop, `end_run` writes the line of an end that a module asked for, of a signal, or of the round limit.
A signal stops the run only between two rounds, so the round that runs finishes.
`say_record` prints a record of the level `written` or lower, and counts a failure for a record of the level `failing` or lower.
After the line of the end, `end_run` calls `say_end` of `src/host/host_end.c`, then `host_unload_all` of `src/deployment/content_stop.c`.
Then it calls `bridge_destroy`, and closes the inspector.

## Functions

| Function | Result |
| --- | --- |
| `run` | Runs the world to its end. Gives 0, or 1 on a failure. |

