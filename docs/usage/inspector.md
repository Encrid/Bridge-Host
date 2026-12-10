# BL-Bridge-Host-Inspector

The library that shows a running world of Bridge to a person or a tool, and its query language.

## Background

A developer must see the entities of a world, their values, and the systems that run on them.
This library holds that view, so each host of Bridge shows a world with the same protocol.
`docs/decisions/inspector.md` tells why the view has this form.
This release gives the query language, which turns a text into the terms of a query of Bridge.

## Install

Each release of the part `inspector` holds the archive `inspector.a` and the header `bridge_host_inspector.h` for each target.
The zip `BL-Bridge-Host-Inspector.zip` of the release holds one folder for each target, and `sha256.txt` holds the digest of the zip.
The header includes `bridge_abi.h` of Bridge. The library uses no other part, and calls no function of Bridge.

## Usage

Give `inspector_compile` the text of a query, a function that finds the slot of a type by its name, and room for the terms.
`docs/extern/inspector/bridge_host_inspector.h.md` tells the language, each type and each message.
