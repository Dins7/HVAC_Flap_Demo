# Quickstart: HVAC Flap Controller

## Purpose

Use this guide to validate the HVAC flap controller POC after implementation. The expected behavior is defined by [spec.md](./spec.md), [data-model.md](./data-model.md), and [contracts/controller-interface.md](./contracts/controller-interface.md).

## Prerequisites

- A local C compiler.
- CMake with CTest available on the command line.
- A shell from the repository root.

## Configure and Build

```bash
cmake -S . -B build
cmake --build build
```

Expected outcome:

- The project configures without errors.
- The controller library, demonstration executable, and unit test executable are built.

## Run Unit Tests

```bash
ctest --test-dir build --output-on-failure
```

Expected outcome:

- Tests pass for all five supported positions.
- Invalid, empty, malformed, differently cased, and unsupported position requests are rejected.
- Current position remains unchanged after rejected requests.
- Same-position requests are accepted without simulated movement.
- Transition records are produced in order for accepted and rejected requests.

## Run Demonstration

```bash
./build/hvac_flap_demo
```

Expected outcome:

- The demonstration starts from a known supported position.
- It commands `FACE`, `FACE_FEET`, `FEET`, `FEET_DEFROST`, and `DEFROST`.
- It submits at least one invalid request.
- It prints the current position after accepted movements.
- It prints ordered transition records.
- It clearly states that the project is a learning POC, not a production automotive HVAC controller.

## Manual Validation Scenarios

1. Request each supported position and confirm the current position matches the last accepted request.
2. Request an unsupported value such as `SIDE` and confirm the current position is preserved.
3. Request an empty or malformed value and confirm the current position is preserved.
4. Request the current position again and confirm the request succeeds without simulated movement.
5. Inspect the transition history and confirm records are chronological and include accepted and rejected outcomes.

## Documentation Check

Confirm `docs/hvac-flap-controller.md` explains:

- POC purpose and non-production scope.
- Supported positions.
- Demonstration flow.
- Validation and rejection behavior.
- Transition logging behavior.
- Build, run, and test commands.
