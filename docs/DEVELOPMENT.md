# Development Guide

This document describes the local development workflow for Mineral Quest.

## Prerequisites

- GCC (C compiler)
- GNU Make
- raylib
- Bear (for generating the compilation database)
- Git

## Building

From the project root:

```bash
make
```

The Makefile compiles all `.c` files under `src/`, creates corresponding object files under `obj/`, and links them into:

```text
bin/game
```

Run the game with:

```bash
make run
```

## Cleaning and Rebuilding

Remove generated build files:

```bash
make clean
```

The current default `make` target performs a clean build before compiling.

This behavior was introduced as a workaround for stale build artifacts: at some point, incremental builds appeared to retain outdated behavior even after source changes.

The exact cause has not yet been established.

**Development note:** Investigate the stale-build issue before removing the clean-build behavior. Potential causes include missing header dependencies, changes to external data or assets that aren't represented in the build dependency graph, and incorrect build timestamps.

## Compilation Database

The project uses Bear to generate `compile_commands.json`:

```bash
make bear
```

This cleans the existing build and records compiler invocations while rebuilding.

The compilation database supports editor features such as code navigation, diagnostics, and language-server analysis.

## Source Code Organization

All C source and header files are located under `src/`.

See `README.md` for the directory overview and `ARCHITECTURE.md` for system responsibilities and relationships.

## Version Control

The project uses Git and GitHub.

GitHub Issues is used for tracking development work.

Recommended practice:
- Keep changes focused.
- Review `git diff` before committing.
- Commit working milestones.
- Avoid mixing unrelated features and refactoring in a single commit.

## Development Conventions

- Preserve the existing C and raylib architecture unless a deliberate design decision calls for a change.
- Prefer understanding existing system ownership before introducing new state or responsibilities.
- Keep performance in mind when designing engine and gameplay systems.
- Verify changes with a build and, where relevant, by running the game.

## Testing and Debugging

Testing infrastructure and debugging conventions have not yet been formally documented.

This section will be expanded as those workflows are established.
