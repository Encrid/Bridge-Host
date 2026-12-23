# .toolchain/tools/workflows.py

`workflows.py` checks that each workflow with a matrix builds each target of the toolchain.
The command `check` runs it.

It also checks that the full gate names each command of a workflow that checks the code: `docs/contributing/tests.md`, *The full gate*.
Such a command is a run of `project.py check`, `project.py test`, `project.py pack` or `analyze.py`, or of a script `.py` of the project outside `.toolchain`.
The command ends before the first word that holds `$`, `"`, `<` or a backtick, and the order of its words does not count.
The section ends at the next heading of level 2. A missing command gives the fault `docs/contributing/tests.md: The full gate does not name python <command>`.

| Function | What it does |
| --- | --- |
| `faults(root, paths, targets, every)` | Gives the faults of the matrix of each workflow. |
| `targeted(text)` | Gives the keys `target` and `gates` of each row of a matrix that names a target. |
| `job_faults(path, text)` | Gives the faults of the gates of the jobs of a workflow: *The jobs of ci.yml*. |
| `command_of(text)` | Gives the words of a command before the first word that holds `$`, `"`, `<` or a backtick. |
| `words_of(command)` | Gives the sorted words of a command. Thus the order of its words does not count. |
| `commands_of(text)` | Gives each command of a workflow that checks the code. |
| `section_of(text)` | Gives the text of the section of the full gate, up to the next heading of level 2. |
| `gate_faults(texts, doc)` | Gives a fault for each command of the workflows that the full gate does not name. |
| `main()` | Reads the workflows and the document, and writes the faults. |

## The workflows

| Workflow | When it runs | What it does |
| --- | --- | --- |
| `ci.yml` | On each pull request. | On each target, it runs the five commands and `pack`, as *The jobs of ci.yml* tells. `docs/contributing/pull_request.md`, *Before you open a pull request*, gives the five commands. |
| `cla.yml` | When `ci` starts on a pull request, and on each new comment of a pull request. | It runs `cla`, which asks the author to sign `cla.md`, and sets the status `cla`. |
| `release.yml` | On each push of a tag `v*` or `*-v*`. | It makes the release of the project or of a part, as *The release* tells. |
| `warm.yml` | On each push to `dev` or `main`. | On each target, it runs `fetch`, `build` and `test --build`, and saves the caches: *The cache of zig* and *The cache of the archives*. |
| `toolchain.yml` | Only in the repository `mc23t`: on each pull request. | On each target of the toolchain, it runs `fetch --toolchain` and `test --toolchain`. On a pull request into `main`, it also runs `test --toolchain --break`. |

No workflow but `warm.yml` runs on the push of a branch. A change reaches `dev` or `main` only through a pull request, and the pull request runs the workflows.
The step `Runner` of `ci.yml` and of `release.yml` gives the runner what the cases need: `.toolchain/docs/runner.py.md`.

## The jobs of ci.yml

The job `gate` has 1 job for each target. The job runs its gates one after the other on 1 build folder, so each gate uses the objects of the gate before it.
A pull request into `main` has 4 gates on each target: `test`, `break`, `branches` and `leaks`.
A pull request into `dev` has `test` on each target, and `branches` and `leaks` on the 2 targets of Linux, whose runners start at once. The gate into `main` runs them on the other targets.

A gate runs also when `check` or a gate before it failed, so 1 run shows the faults of each gate. No case runs 2 times on 1 kind of build:

| Gate | The build | The cases |
| --- | --- | --- |
| `test` | As the package. | As written. |
| `break` | As the package. | Only the false variants. |
| `branches` | With the probes of `--branches`. | As written. |
| `leaks` | With the counts of `--leaks`. | As written. |

The line `gates` of a target in the matrix names the gates of its job. A target can have 2 or more lines with different gates, and then each line is a job of its own.
Use that only for a target where 1 job ends later than 2 jobs, with the wait for a runner. A macOS runner can wait longer than its gates take, so a macOS target gets 1 job.
`job_faults` checks that the jobs of each target together run each gate 1 time:

- `<path>: no job of <target> runs the gate <gate>`, also for a target with no `gates`;
- `<path>: <target> runs the gate <gate> <count> times`;
- `<path>: no step runs the gate <gate> of <target>`.

A job has a limit of 120 minutes. A project whose gates take longer divides them into 2 jobs.
Each job prepares its runner with `runner.py`, and runs `fetch`. The job with the gate `test` also runs `check` before its gates, and `pack` after them.

The gate runs only for the groups that `scope.py` gives for the pull request: `.toolchain/docs/scope.py.md`. A pull request into `main` runs it for those groups and for the groups that state `whole = true`.
If no group tests the change, the step writes `no case group tests this change`, and runs no case.

`git diff --name-only` of the base and the head of the pull request gives the changed paths. `check` and `pack` always run for the whole project.
The step keeps the output of `scope.py` in a variable first. Thus a fault of the tool stops the step.

The variable `PYTHONUNBUFFERED` makes the runner write each line at once. Thus a job that stops at its limit still shows its last case.

The job `check` has a job for each target, with the name `check (<target>, <runner>, <architecture>)`. The rules of the branches `dev` and `main` ask for these 6 names.
Each such job waits for all the jobs of `gate`, and passes only if each of them passed.

## The cache of zig

zig hashes the content of each input, and `fetch` checks the stamp of each source. Thus a kept cache or source gives the same result as a new one.
A hosted runner of GitHub starts each job with an empty workspace. Thus `actions/cache` gives each job its cache of zig.

`warm.yml` keeps `[build] cache` of `.toolchain/toolchain.toml` and `build/trees`, the syntax trees of the copy in which calls can fail.
`ci.yml` only reads them. Thus a run of a pull request saves no entry of zig.
`release.yml` reads no cache of zig, so a release comes from no kept object.

The key is the target, the digest of `.toolchain/toolchain.toml`, the digest of the files of `.toolchain` that change a build, and the commit. A job that fails saves no cache.
A job takes the newest entry of its target and digests. Else it takes the newest entry of its target and of its `.toolchain/toolchain.toml`, which pins the version of zig.
Thus a change of a tool or of a pin does not start from nothing.

An entry of other tools gives no old output. `build.py`, its modules and the scripts of a step are inputs of the step: `.toolchain/docs/build.py.md`, *The runner zig*.
zig keys each object by its command and the digests of its inputs.
`rewrite.py` keys each tree by its flags, the files of its scan, `rewrite.py` and `scan.py`: `.toolchain/docs/rewrite.py.md`, *The kept trees*.

A push to `dev` does not stop the run of `warm.yml` that is not finished. A newer push takes the place of a run that waits.

A run of a pull request can read the caches of its base branch: https://docs.github.com/en/actions/reference/workflows-and-actions/dependency-caching.
Thus each pull request into `dev` starts with the cache of `warm.yml`.

`warm.yml` runs `test --build` after `build`, so it makes the trees of `fail` for the head of `dev`. Thus the gate `test` of a pull request into `dev` dumps only the trees of the files that it changes.

## The cache of the archives

Each job that runs `fetch` first reads `build/archives` from a cache, so it does not download zig again: `.toolchain/docs/fetch.py.md`, *The shared archives*.
The key holds the system and the architecture of the runner, and the digest of `.toolchain/toolchain.toml`, which pins each archive of zig by its sha256.
It also holds the digest of `.toolchain/project.toml` and `.toolchain/config`, which pin each `[[source]]`. If only a source changed, a job takes the older cache, and downloads only that source.
`fetch` checks the sha256 of a kept archive before it uses it. Thus a changed cache gives no different zig, and `release.yml` can read it too.

A job saves the cache directly after `fetch`, when no cache had its key. Thus also a job that fails later saves it, and a new run of a pull request starts warm.
A pull request reads the caches of its own runs, of its base branch and of `main`. `warm.yml` saves one on `dev` and on `main`. A pull request that changes `toolchain.toml`, and a release before the end of `warm.yml`, find none.

`release.yml` only reads it, since a cache of a tag serves only that tag.

## The release

`release.yml` runs on the tag of a release: `docs/contributing/pull_request.md`, *The release*.
It gives the tag to the tools with `--tag`. A tag `<part>-v<major>.<minor>.<patch>` names a part, and a tag `v<major>.<minor>.<patch>` names the project.
`release.yml` does these steps:

1. It makes a draft release, with the name of the tag.
2. On each target of its matrix, it prepares the runner with `runner.py`, then runs `fetch` and `pack --target <target>`. It runs no test, because the pull request from `dev` into `main` tested the tree of the tag.
3. On each target, it adds the zip of the target to the draft.
4. It runs `join`, which joins the zips of the targets of the part of the tag. For the tag of the project, `join` joins nothing.
5. For the tag of the project, it adds `sha256.txt`, with the sha256 of each zip, to the draft.
6. For the tag of a part, it removes the zips of the targets from the draft. It adds `<name>.zip` and its `sha256.txt` in their place.
7. It publishes the release. The title of the release of a part is `<name> v<major>.<minor>.<patch>`, and it is not the latest release.

Thus the release of a part has 2 files: `<name>.zip`, with a folder for each target, and `sha256.txt`.

A project that uses the release of a project names the zip of each target in a `[[source]]`, with the sha256 that `sha256.txt` gives.
A project that uses the release of a part names `<name>.zip` in one `[[source]]`, with `top = "{target}"`.
`.toolchain/docs/project.toml.md`, *[[source]]*, gives the keys.

## The check

`main` reads each file `.github/workflows/<name>.yml` of the project.
A line `- target: <name>` names a target of the matrix of the workflow.
A workflow with no such line has no matrix, and `main` does not check it.

For a workflow with a matrix, `main` writes these faults:

- `<path>: the matrix does not build <target>`, for each target of the project that the matrix does not name.
- `<path>: <name> is not a target of the project`, for each name that `[project] targets` does not have.

The targets of the project are those of `[project] targets`: `.toolchain/docs/project.toml.md`, *[project]*.
The matrix of the workflow `toolchain.yml` of `.github/workflows` must name each target of `.toolchain/toolchain.toml` instead, because it tests the toolchain on each target.
Its fault for a name is then `<path>: <name> is not a target of the toolchain`.

Thus a new target of `.toolchain/toolchain.toml` needs a line in each matrix.
If it finds no fault, `main` writes `no fault in <number> workflows`.

## Functions

| Function | Result |
| --- | --- |
| `faults(root, paths, targets, every)` | Gives the faults of the workflows `paths`, with the targets of the project `targets`, and with each target of the toolchain `every` for `toolchain.yml`. |
| `main()` | Runs the check. |
