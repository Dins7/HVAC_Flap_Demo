# Implementation Plan: HVAC Flap Controller

**Branch**: `main` | **Date**: 2026-06-30 | **Spec**: [spec.md](./spec.md)

**Input**: Feature specification from `specs/001-hvac-flap-controller/spec.md`

**Note**: This template is filled in by the `/speckit-plan` command. See `.specify/templates/plan-template.md` for the execution workflow.

## Summary

Build a local proof-of-concept HVAC flap controller that manages one simulated flap actuator, accepts exactly five supported flap positions, rejects invalid requests without changing state, reports current state, and records transition history. The technical approach is a small modular C command-line/library-style project with separate responsibilities for controller state, position validation, simulated movement, transition logging, demonstration entry point, unit tests, and documentation.

## Technical Context

**Language/Version**: C17

**Primary Dependencies**: C standard library only for runtime behavior; CMake and CTest for build and test orchestration

**Storage**: In-memory state and transition history for the running demonstration

**Testing**: CTest-driven unit test executable built with the project

**Target Platform**: Local developer workstation with a standard C compiler and command-line environment

**Project Type**: Single-project C library plus demonstration CLI

**Performance Goals**: Complete the full five-position demonstration sequence fast enough for interactive use, with each command producing an immediate success or failure outcome

**Constraints**: No hardware integration, no safety-critical behavior, exact symbolic position validation after trimming surrounding whitespace, and deterministic logs suitable for unit tests

**Scale/Scope**: One simulated actuator, five supported positions, local demo run, unit-test coverage for all specified behaviors

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

The project constitution is currently the default uncustomized template and does not define enforceable gates. No constitution violations are present.

Post-design re-check: PASS. The Phase 1 design keeps the POC small, testable, documented, and within the one-actuator scope. No constitution-specific gates apply.

## Project Structure

### Documentation (this feature)

```text
specs/001-hvac-flap-controller/
├── plan.md              # This file (/speckit-plan command output)
├── research.md          # Phase 0 output (/speckit-plan command)
├── data-model.md        # Phase 1 output (/speckit-plan command)
├── quickstart.md        # Phase 1 output (/speckit-plan command)
├── contracts/           # Phase 1 output (/speckit-plan command)
└── tasks.md             # Phase 2 output (/speckit-tasks command - NOT created by /speckit-plan)
```

### Source Code (repository root)

```text
include/
└── hvac_flap_controller.h

src/
├── hvac_flap_controller.c
├── hvac_flap_positions.c
├── hvac_flap_simulation.c
├── hvac_flap_log.c
└── main.c

tests/
└── test_hvac_flap_controller.c

docs/
└── hvac-flap-controller.md

CMakeLists.txt
```

**Structure Decision**: Use a single C project with a small public header, internal source modules, one demonstration entry point, one focused unit test executable, and POC documentation. This matches the feature scope and avoids unnecessary application layers.

## Complexity Tracking

> **Fill ONLY if Constitution Check has violations that must be justified**

| Violation | Why Needed | Simpler Alternative Rejected Because |
|-----------|------------|-------------------------------------|
| None | N/A | N/A |
