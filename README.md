# TRACommandWS

A legacy CATIA V5 CAA C++ workspace for CATIA add-in commands and utilities. It includes a bolt-generation command, supporting geometry commands, dialogs/resources, and a batch PDF utility.

## Bolt command

The `CreateBolt` command offers metric sizes M5–M64, uses a size table for pitch and thread-length bands, validates length and selected dimensions, and creates a new CATPart with a hexagonal head and cylindrical shank/thread sections. It is a simplified solid: the “thread” is represented by a smaller-diameter cylinder, not a modeled helical thread.

## Workspace layout

- `TRACommandFW/TRACommandMod.m`: add-in registration, bolt feature, geometry commands, UI definitions, and CAA resources.
- `TRACommandFW/TRABatchMod.m`: batch PDF helper.
- `TRACommandFW/TRAClassMod.m`: CAA module build descriptor.
- `TRACommandFW/CNext`: dictionaries and source resource catalogs.
- `ToolsData/VisualStudio2005`: legacy Visual Studio solution and project descriptors.

## Build environment

This is a Windows `win_b64` CAA workspace. The included environment evidence targets CATIA V5 R19 / B19 and the Visual Studio 2005-era toolchain. A compatible CATIA installation, licensed CAA/RADE development environment, and corresponding compiler/build tools are required; they are not included here. The archived project was not compiled or run in this preparation environment. Recreate the CATIA environment configuration for your own installation before building or launching it.

## Package hygiene

The prepared upload omits compiled outputs, object/PDB files, generated build directories, cached IDE state, CATIA settings/logs, personal environment dumps, machine-specific launch configuration, and imported-interface stubs that point into a local CATIA installation. CATIA SDK headers and binaries must come from the recipient's licensed installation. See `UPLOAD_REVIEW.md` for the review and limitations.

## Rights and repository visibility

The sources include Dassault Systèmes copyright notices and depend on CATIA APIs. Confirm you have permission to store and share this code before uploading. Keep the repository private unless you have explicit clearance for public redistribution.
