---
okf_version: "0.2"
---

# ext-glslang

1:1 PHP bindings of glslang's C API at the 15.1.0 API: shaders and their input, preprocessing with PHP include callbacks, parsing, programs, linking, I/O mapping, resource limits, and SPIR-V generation as a byte string. Version 0.11.0. Linux and macOS.

# API

* [Bindings](api/bindings.md) — Functions, handles, structs and constants by stub.

# Architecture

* [Handles](architecture/handles.md) — Identity table, delete, what the binding owns for each shader and program, and the refusals that read it.
* [Structs](architecture/structs.md) — The input and its include callbacks in, resources both ways, SPIR-V out.

# Runbooks

* [Build, install, test](runbooks/build.md) — Finding and linking glslang on each platform, release and probe builds, and the runs that gate a commit.
* [Adding a binding](runbooks/adding-a-binding.md) — Stub, gen_stub, one C file per stub, `config.m4`, coverage.
