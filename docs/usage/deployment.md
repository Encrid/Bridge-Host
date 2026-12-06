# BL-Bridge-Host-Deployment

The library that reads a deployment of Bridge-Host, for a host that runs Bridge in its own loop.

## Background

`bridge-host` runs a deployment in its own rounds. A host of a different kind runs Bridge in the loop of another program, such as an engine of games.
That host still needs the deployment files, read with the same rules, and the same refusals.
This library holds the reading of the deployment, and `bridge-host` links it too. Thus both read a file in the same way.

The library reads and checks the files. It gives what Bridge needs: the world with its backends and its orders, and the content to look at.
It states each module that the host found, and tells each name of a module that no file holds.
The look at the content, the watches, the loads and the rounds stay with the host.

## Install

Each release of the part `deployment` holds the archive `deployment.a` and the header `bridge_host_deployment.h` for each target.
The release has one zip, `BL-Bridge-Host-Deployment.zip`, with a folder for each target. The release lists its digest in `sha256.txt`.
The library uses the part `manifest`, Bridge, and the library of the system of mosl. The host links `manifest.a`, `bridge.a` and `os.a` too.

## Usage

The host defines `say` and `say_part`, which take each line that the library writes.
Open a deployment with `deploy_open`, and read its world with `deploy_get`. State each module with `deploy_state`, and check the names with `deploy_unfound`.
`deploy_files_open` reads a file of the host with the same rules, with no check of its keys.
`docs/extern/deployment/bridge_host_deployment.h.md` tells each type and each function.
