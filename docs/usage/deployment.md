# BL-Bridge-Host-Deployment

The library that reads a deployment of Bridge-Host, for a host that runs Bridge in its own loop.

## Background

`bridge-host` runs a deployment in its own rounds. A host of a different kind runs Bridge in the loop of another program, such as an engine of games.
That host still needs the deployment files, read with the same rules, and the same refusals.
This library holds the reading of the deployment, and `bridge-host` links it too. Thus both read a file in the same way.

The library reads and checks the files. It gives what Bridge needs: the world with its backends and its orders, and the content to look at.
It looks at the content, watches it, and loads, replaces and unloads its modules, through the calls of Bridge that the host gives.
The rounds and the phases stay with the host.

## Install

Each release of the part `deployment` holds the archive `deployment.a` and the header `bridge_host_deployment.h` for each target.
The release has one zip, `BL-Bridge-Host-Deployment.zip`, with a folder for each target. The release lists its digest in `sha256.txt`.
The library uses the part `manifest`, Bridge, and the library of the system of mosl. The host links `manifest.a`, `bridge.a` and `os.a` too.

## Usage

The host defines `say` and `say_part`, which take each line that the library writes.
Open a deployment with `deploy_open`, and make the world of Bridge from `deploy_get`.
Then open its content with `deploy_content_open`, and look at it with `deploy_content_look`: once at the start, then in the loop of the host.
Before the world ends, unload its modules with `deploy_content_unload`.
`deploy_files_open` reads a file of the host with the same rules, with no check of its keys.
`docs/extern/deployment/bridge_host_deployment.h.md` tells each type and each function.
