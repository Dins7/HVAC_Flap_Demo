# HVAC Flap Controller POC

This project is a local learning proof of concept for practicing the GitHub
Spec Kit and Codex CLI workflow. It is not a production automotive HVAC
controller and does not integrate with vehicle hardware, safety mechanisms,
sensors, calibration data, diagnostics, or persistent storage.

## Supported Positions

The controller manages one simulated HVAC flap actuator. It accepts exactly
these symbolic positions after trimming surrounding whitespace:

- `FACE`
- `FACE_FEET`
- `FEET`
- `FEET_DEFROST`
- `DEFROST`

Different casing, empty values, malformed values, and plausible but unsupported
outlet modes such as `SIDE` are rejected.

## Demonstration Flow

The `hvac_flap_demo` executable initializes the controller at `FACE`, commands
all five supported positions in one run, submits an invalid request, prints the
current position after each request, and prints the ordered transition history.

Build and run:

```bash
cmake -S . -B build
cmake --build build
./build/hvac_flap_demo
```

## Validation Behavior

Valid requests are accepted. If the target differs from the current position,
the controller simulates movement and updates the current position. If the
target is already current, the request succeeds without simulated movement.

Invalid requests return `rejected-invalid-position`, preserve the existing
current position, and still append a transition record so the demonstration
sequence remains auditable.

## Transition Logging

Each request appends a deterministic in-memory transition record with:

- Sequence number
- Previous position
- Requested value
- Resulting position
- Accepted or rejected flag
- Movement-performed flag
- Outcome

Records are kept in chronological order for the current run. The demo uses a
fixed in-memory capacity because persistence and production diagnostics are out
of scope.

## Source Responsibility Map

- `include/hvac_flap_controller.h`: public types and operations
- `src/hvac_flap_controller.c`: controller initialization, request handling,
  state update, and public history access
- `src/hvac_flap_positions.c`: symbolic position parsing, whitespace trimming,
  and display strings
- `src/hvac_flap_simulation.c`: simulated movement decision
- `src/hvac_flap_log.c`: deterministic transition record append behavior
- `src/main.c`: demonstration CLI
- `tests/test_hvac_flap_controller.c`: unit tests for supported positions,
  invalid requests, same-position no-op behavior, state reporting, and
  transition history

## Checks

```bash
ctest --test-dir build --output-on-failure
```

The CTest suite includes a unit test executable and a quickstart demo target.
