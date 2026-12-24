# BL-Bridge-Host-Inspector

The library that shows a running world of Bridge to a person or a tool, and its query language.

## Background

A developer must see the entities of a world, their values, and the systems that run on them.
This library holds that view, so each host of Bridge shows a world with the same protocol.

This release gives the query language, which turns a text into the terms of a query of Bridge.
It also gives the protocol: requests of JSON-RPC 2.0, served in the process or over HTTP, and a server on a socket of TCP.
The requests read the modules, the profile, the usage, the types, the tables, the components of each entity, and the changes since a tick.

## Install

Each release of the part `inspector` holds the archives `inspector.a` and `inspector_serve.a`, and their headers, for each target.
The zip `BL-Bridge-Host-Inspector.zip` of the release holds one folder for each target, and `sha256.txt` holds the digest of the zip.
The header includes `bridge.h` of Bridge. The library uses no other part, and calls no function of Bridge: the host gives each read and each write of the world.
The archive `inspector_serve.a` serves the inspector on a socket. It uses the sockets of mosl: link `os.a` of mosl with it.

## Usage

Give `inspector_compile` the text of a query, a function that finds the slot of a type by its name, and room for the terms.
For example, `game:Item, !game:Gone(up 0), ~game:Body || ~game:Speed` asks for items whose owner is not gone, and whose body or speed changed.

To serve the protocol:

1. Open an inspector with `inspector_open`. Give it a source that wraps the functions of Bridge with the same names, for the world.
   The inspector is read only, unless `identity` of the config names the module that its changes write as.
2. Between 2 phases, give each request that came to `inspector_answer`, and send the answer that it points to.
3. Over HTTP, read the bytes of a connection with `inspector_http_read` first. Then check the head with `inspector_http_is_host`: for false, answer with the status 403.
   Send the head of `inspector_http_write_head` before the answer.
   Or open a server with `inspector_listen` of `bridge_host_inspector_serve.h`, and call `inspector_serve` between 2 phases.
   Bridge-Host does so when `[inspector] socket` is on: `docs/usage/host.md`, *The world*.

`docs/extern/inspector/bridge_host_inspector.h.md` tells the language, each type and each message.
