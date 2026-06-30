# Feature Specification: HVAC Flap Controller

**Feature Branch**: `main`

**Created**: 2026-06-29

**Status**: Draft

**Input**: User description: "Read the file `high-lvl-reqs.txt`. Generate a complete feature specification according to the `speckit-specify` skill instructions. Create the output under `specs/001-hvac-flap-controller/spec.md`. Also generate any associated requirements checklist required by the skill. This project is a demonstration POC intended to learn the GitHub Spec Kit and Codex CLI workflow rather than develop a production automotive HVAC controller."

## User Scenarios & Testing *(mandatory)*

### User Story 1 - Command a Valid Flap Position (Priority: P1)

As a POC user, I want to request a supported HVAC flap position so that I can demonstrate that the controller accepts valid commands and moves the flap state to the requested outlet mode.

**Why this priority**: Valid position control is the core behavior of the demonstration. Without it, the POC cannot show an HVAC flap controller workflow.

**Independent Test**: Can be fully tested by starting from a known current position, requesting each supported position, and confirming that the reported current position matches the request after simulated movement completes.

**Acceptance Scenarios**:

1. **Given** the controller is initialized at a known position, **When** the user requests `FACE`, **Then** the controller accepts the request, simulates movement, reports `FACE` as the current position, and records the state transition.
2. **Given** the controller is initialized at any supported position, **When** the user requests `FACE_FEET`, `FEET`, `FEET_DEFROST`, or `DEFROST`, **Then** the controller accepts the request, simulates movement, reports the requested position as current, and records the state transition.
3. **Given** the requested position is already current, **When** the user requests that same position again, **Then** the controller treats the request as valid, leaves the current position unchanged, and records that no physical position change was required.

---

### User Story 2 - Reject an Invalid Position Request (Priority: P2)

As a POC user, I want invalid flap position requests to be rejected so that the demonstration shows clear input validation and protects the current controller state from unsupported commands.

**Why this priority**: Validation is required to demonstrate predictable behavior and is important for learning how Spec Kit captures acceptance criteria and edge cases.

**Independent Test**: Can be fully tested by setting the controller to a known valid position, submitting invalid requests, and confirming that each invalid request is rejected without changing the current position.

**Acceptance Scenarios**:

1. **Given** the controller is at `FEET`, **When** the user requests an unsupported position such as `SIDE`, **Then** the controller rejects the request, keeps `FEET` as the current position, and records the rejected request.
2. **Given** the controller is ready to accept requests, **When** the user submits an empty, missing, or malformed position value, **Then** the controller rejects the request with a clear failure outcome and preserves the current position.

---

### User Story 3 - Inspect Current State and Transition History (Priority: P3)

As a POC user, I want to inspect the current flap position and state transition log so that I can verify and explain the controller behavior during the Spec Kit and Codex CLI workflow demonstration.

**Why this priority**: State inspection and logging make the POC demonstrable and testable after the core control and validation behaviors exist.

**Independent Test**: Can be fully tested by performing a sequence of valid and invalid requests, then confirming that the current position and transition records reflect the accepted and rejected actions in order.

**Acceptance Scenarios**:

1. **Given** the controller has completed a valid position request, **When** the user asks for the current flap position, **Then** the controller returns the last accepted supported position.
2. **Given** the user has submitted several valid and invalid requests, **When** the transition log is inspected, **Then** the log shows the initial position, accepted transitions, rejected requests, and resulting positions in chronological order.

---

### User Story 4 - Demonstrate POC Deliverables (Priority: P4)

As a project learner, I want the POC to include modular source organization, unit tests, and documentation so that I can practice the GitHub Spec Kit and Codex CLI workflow from specification through implementation artifacts.

**Why this priority**: These deliverables support the learning objective, but they are secondary to the controller behavior itself.

**Independent Test**: Can be tested by reviewing the produced project artifacts and confirming that they include separate controller responsibilities, automated checks for required behaviors, and documentation that explains how to build, test, and demonstrate the POC.

**Acceptance Scenarios**:

1. **Given** the POC artifacts are complete, **When** a learner reviews the project structure, **Then** the controller behavior, validation behavior, simulation behavior, logging behavior, and tests are separated into clear responsibilities.
2. **Given** the POC artifacts are complete, **When** a learner follows the documentation, **Then** they can understand the supported flap positions, run the demonstration, run the tests, and continue the Spec Kit workflow.

### Edge Cases

- A request uses a supported position name with different letter case or extra surrounding whitespace.
- A request is empty, missing, or otherwise malformed.
- A request uses a plausible but unsupported HVAC outlet mode.
- A valid request targets the same position that is already current.
- Multiple requests are submitted sequentially and each must leave an auditable transition record.
- The transition log is inspected before any movement request has been accepted.

## Requirements *(mandatory)*

### Functional Requirements

- **FR-001**: The controller MUST manage exactly one HVAC flap actuator for this POC.
- **FR-002**: The controller MUST support exactly these flap positions: `FACE`, `FACE_FEET`, `FEET`, `FEET_DEFROST`, and `DEFROST`.
- **FR-003**: The controller MUST initialize to a known supported position before accepting movement requests.
- **FR-004**: The controller MUST accept movement requests for any supported flap position.
- **FR-005**: The controller MUST simulate actuator movement for every accepted request that changes the current position.
- **FR-006**: The controller MUST make the requested supported position the current position after simulated movement completes.
- **FR-007**: The controller MUST provide the current flap position on request.
- **FR-008**: The controller MUST reject requests that do not match a supported flap position.
- **FR-009**: The controller MUST preserve the existing current position after rejecting an invalid request.
- **FR-010**: The controller MUST provide a clear success or failure outcome for each position request.
- **FR-011**: The controller MUST log every accepted state transition with the previous position, requested position, resulting position, and outcome.
- **FR-012**: The controller MUST log every rejected request with the rejected value, current position, and rejection outcome.
- **FR-013**: The controller MUST expose enough transition history for a user to verify the order and result of a demonstration sequence.
- **FR-014**: The project MUST include automated unit tests covering all supported positions, invalid request rejection, current-position reporting, same-position requests, and transition logging.
- **FR-015**: The project MUST include documentation that explains the POC purpose, supported positions, demonstration flow, validation behavior, logging behavior, and how to run the checks.
- **FR-016**: The project MUST organize the POC into clear modules for controller state, request validation, movement simulation, transition logging, and demonstration entry points.
- **FR-017**: The POC MUST explicitly communicate that it is a learning demonstration and not a production automotive HVAC controller.

### Key Entities

- **Flap Position**: A supported target or current state for the single HVAC flap actuator. Valid values are `FACE`, `FACE_FEET`, `FEET`, `FEET_DEFROST`, and `DEFROST`.
- **Position Request**: A user-provided attempt to move the flap to a named position. It includes the requested value and results in either an accepted movement/no-op or a rejection.
- **Actuator State**: The current known state of the single simulated flap actuator, including its current flap position.
- **Transition Record**: An auditable record of a request outcome, including the prior position, request value, resulting position, whether the request was accepted or rejected, and the order in which it occurred.

## Success Criteria *(mandatory)*

### Measurable Outcomes

- **SC-001**: A user can command each of the five supported flap positions and verify the resulting current position in a single demonstration run.
- **SC-002**: 100% of unsupported, empty, or malformed position requests are rejected without changing the previously valid current position.
- **SC-003**: 100% of accepted movement requests produce a transition record that identifies the prior position, requested position, resulting position, and successful outcome.
- **SC-004**: 100% of rejected requests produce a transition record that identifies the rejected value, preserved current position, and failed outcome.
- **SC-005**: Automated checks cover every supported position and every documented edge case in this specification.
- **SC-006**: A new project learner can follow the documentation to run the demonstration and checks in under 10 minutes from a prepared development environment.
- **SC-007**: Reviewers can identify the separate responsibilities for controller state, validation, simulation, logging, and tests without needing external explanation.

## Assumptions

- The POC is intended for local demonstration and learning, not deployment in a vehicle or safety-critical environment.
- The controller manages one simulated actuator only; multiple actuators, sensors, calibration, diagnostics, and real hardware integration are out of scope.
- Position names are treated as exact symbolic values after trimming surrounding whitespace; unsupported casing is rejected unless later clarified as required.
- The initial position is a known supported position selected by the implementation plan.
- Simulated movement only needs to demonstrate state change behavior; physical timing, torque, sensor feedback, and mechanical limits are out of scope.
- Logging is required for verification and demonstration, not for regulatory audit or production diagnostics.
- Documentation is limited to the POC purpose, behavior, build/run/test guidance, and workflow learning notes.
