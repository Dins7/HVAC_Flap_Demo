# Tasks: HVAC Flap Controller

**Input**: Design documents from `specs/001-hvac-flap-controller/`

**Prerequisites**: [plan.md](./plan.md), [spec.md](./spec.md), [research.md](./research.md), [data-model.md](./data-model.md), [contracts/controller-interface.md](./contracts/controller-interface.md), [quickstart.md](./quickstart.md)

**Tests**: Unit tests are required by FR-014 and must be written before implementation tasks in each user story.

**Organization**: Tasks are grouped by user story to enable independent implementation and testing of each story.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel because it touches different files and has no dependency on incomplete tasks in the same phase.
- **[Story]**: Maps the task to a user story from [spec.md](./spec.md).
- Every task includes an exact file path.

## Path Conventions

- Source: `src/`
- Public interface: `include/`
- Tests: `tests/`
- Documentation: `docs/`
- Feature artifacts: `specs/001-hvac-flap-controller/`

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Initialize the C17 project structure and build/test entry points.

- [X] T001 Create CMake project with C17 library, demo executable, unit test executable, and CTest registration in `CMakeLists.txt`
- [X] T002 [P] Create public controller interface skeleton in `include/hvac_flap_controller.h`
- [X] T003 [P] Create controller implementation skeleton in `src/hvac_flap_controller.c`
- [X] T004 [P] Create position helper implementation skeleton in `src/hvac_flap_positions.c`
- [X] T005 [P] Create simulation implementation skeleton in `src/hvac_flap_simulation.c`
- [X] T006 [P] Create transition log implementation skeleton in `src/hvac_flap_log.c`
- [X] T007 [P] Create demonstration entry point skeleton in `src/main.c`
- [X] T008 [P] Create unit test harness skeleton in `tests/test_hvac_flap_controller.c`
- [X] T009 [P] Create POC documentation skeleton in `docs/hvac-flap-controller.md`

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Define shared data types and minimal controller initialization needed before any user story can be implemented.

**Critical**: No user story work can begin until this phase is complete.

- [X] T010 Define flap position, request result, controller state, and transition record types in `include/hvac_flap_controller.h`
- [X] T011 Define public operations for initialize, request position, get current position, and get transition history in `include/hvac_flap_controller.h`
- [X] T012 Implement deterministic transition record append/count/access primitives in `src/hvac_flap_log.c`
- [X] T013 Implement controller initialization with a known supported initial position in `src/hvac_flap_controller.c`
- [X] T014 Implement basic current-position query behavior in `src/hvac_flap_controller.c`
- [X] T015 Wire all shared source files into the library and test targets in `CMakeLists.txt`

**Checkpoint**: Build succeeds, the test executable runs, and a controller can be initialized and queried for its current position.

---

## Phase 3: User Story 1 - Command a Valid Flap Position (Priority: P1) MVP

**Goal**: Accept supported flap position requests, simulate movement, update current position, and record accepted transitions.

**Independent Test**: Start from a known position, request each supported position, and confirm the current position and transition record match each accepted request.

### Tests for User Story 1

- [X] T016 [US1] Add unit tests for all five supported position requests and resulting current positions in `tests/test_hvac_flap_controller.c`
- [X] T017 [US1] Add unit test for same-position accepted no-op behavior in `tests/test_hvac_flap_controller.c`

### Implementation for User Story 1

- [X] T018 [P] [US1] Implement supported position name parsing and whitespace trimming in `src/hvac_flap_positions.c`
- [X] T019 [P] [US1] Implement simulated movement outcome for accepted different-position requests in `src/hvac_flap_simulation.c`
- [X] T020 [US1] Implement accepted request handling, current-position update, and same-position no-op handling in `src/hvac_flap_controller.c`
- [X] T021 [US1] Record accepted movement and accepted no-op transition records from valid requests in `src/hvac_flap_controller.c`
- [X] T022 [US1] Print valid request outcomes and current positions in the demonstration flow in `src/main.c`

**Checkpoint**: User Story 1 is independently functional and testable through unit tests and the demonstration executable.

---

## Phase 4: User Story 2 - Reject an Invalid Position Request (Priority: P2)

**Goal**: Reject unsupported, empty, malformed, and differently cased requests without changing the current flap position.

**Independent Test**: Set a known current position, submit invalid requests, and confirm each request fails while the current position remains unchanged.

### Tests for User Story 2

- [X] T023 [US2] Add unit tests for unsupported, empty, malformed, and differently cased position requests in `tests/test_hvac_flap_controller.c`
- [X] T024 [US2] Add unit test confirming invalid requests preserve the previous current position in `tests/test_hvac_flap_controller.c`

### Implementation for User Story 2

- [X] T025 [US2] Implement invalid position rejection results in `src/hvac_flap_positions.c`
- [X] T026 [US2] Preserve current controller state after invalid requests in `src/hvac_flap_controller.c`
- [X] T027 [US2] Record rejected request transition records with rejected value and preserved position in `src/hvac_flap_controller.c`
- [X] T028 [US2] Print invalid request failure outcome and preserved current position in `src/main.c`

**Checkpoint**: User Stories 1 and 2 both work independently and invalid requests cannot corrupt controller state.

---

## Phase 5: User Story 3 - Inspect Current State and Transition History (Priority: P3)

**Goal**: Expose the current flap position and chronological transition history for accepted and rejected requests.

**Independent Test**: Run a mixed sequence of valid and invalid requests, then verify the current position and ordered transition records reflect the sequence.

### Tests for User Story 3

- [X] T029 [US3] Add unit tests for current-position reporting after mixed request sequences in `tests/test_hvac_flap_controller.c`
- [X] T030 [US3] Add unit tests for chronological transition history fields and sequence numbers in `tests/test_hvac_flap_controller.c`

### Implementation for User Story 3

- [X] T031 [US3] Implement transition history access with chronological ordering in `src/hvac_flap_log.c`
- [X] T032 [US3] Expose transition history through public controller operations in `src/hvac_flap_controller.c`
- [X] T033 [US3] Print ordered transition history in the demonstration flow in `src/main.c`

**Checkpoint**: User Stories 1, 2, and 3 are independently functional and observable through current-state and transition-history output.

---

## Phase 6: User Story 4 - Demonstrate POC Deliverables (Priority: P4)

**Goal**: Provide modular source organization, automated tests, and documentation that support learning the Spec Kit and Codex CLI workflow.

**Independent Test**: Review the project artifacts and follow the documentation to build, test, and run the POC.

### Tests for User Story 4

- [X] T034 [US4] Add unit test coverage summary assertions or named test cases for every documented edge case in `tests/test_hvac_flap_controller.c`
- [X] T035 [US4] Add a quickstart validation test target or CTest label for the full POC behavior in `CMakeLists.txt`

### Implementation for User Story 4

- [X] T036 [P] [US4] Complete POC documentation with purpose, non-production scope, supported positions, validation behavior, logging behavior, and commands in `docs/hvac-flap-controller.md`
- [X] T037 [US4] Add a source responsibility map matching the planned modules in `docs/hvac-flap-controller.md`
- [X] T038 [P] [US4] Ensure demonstration output states this is a learning POC and not a production automotive HVAC controller in `src/main.c`
- [X] T039 [US4] Verify the implemented source layout matches the plan structure in `specs/001-hvac-flap-controller/plan.md`

**Checkpoint**: The POC can be reviewed, tested, and demonstrated as a complete Spec Kit learning artifact.

---

## Phase 7: Polish & Cross-Cutting Concerns

**Purpose**: Final verification and cleanup across all user stories.

- [X] T040 [P] Run formatting and remove avoidable compiler warnings in `include/hvac_flap_controller.h`
- [X] T041 [P] Run formatting and remove avoidable compiler warnings in `src/hvac_flap_controller.c`
- [X] T042 [P] Run formatting and remove avoidable compiler warnings in `src/hvac_flap_positions.c`
- [X] T043 [P] Run formatting and remove avoidable compiler warnings in `src/hvac_flap_simulation.c`
- [X] T044 [P] Run formatting and remove avoidable compiler warnings in `src/hvac_flap_log.c`
- [X] T045 [P] Run formatting and remove avoidable compiler warnings in `tests/test_hvac_flap_controller.c`
- [X] T046 Validate build and tests using the commands in `specs/001-hvac-flap-controller/quickstart.md`
- [X] T047 Update quickstart expected outcomes if implementation output wording differs while preserving behavior in `specs/001-hvac-flap-controller/quickstart.md`

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies; can start immediately.
- **Foundational (Phase 2)**: Depends on Setup completion; blocks all user stories.
- **User Story 1 (Phase 3)**: Depends on Foundational completion and is the MVP.
- **User Story 2 (Phase 4)**: Depends on Foundational completion; can be implemented after or alongside US1 if shared controller changes are coordinated.
- **User Story 3 (Phase 5)**: Depends on Foundational completion; benefits from US1 and US2 transition records for full mixed-sequence validation.
- **User Story 4 (Phase 6)**: Depends on selected behavior stories being complete enough to document and demonstrate.
- **Polish (Phase 7)**: Depends on all desired user stories being complete.

### User Story Dependencies

- **US1 (P1)**: No dependency on other user stories; delivers MVP control of supported positions.
- **US2 (P2)**: No behavioral dependency on US1, but reuses shared request-processing paths from the foundational controller.
- **US3 (P3)**: Can expose state independently, but full value comes after accepted and rejected request records exist.
- **US4 (P4)**: Depends on implemented artifacts from US1-US3 for complete documentation and demonstration.

### Within Each User Story

- Write the story's unit tests first and verify they fail before implementation.
- Implement helpers before controller orchestration when they touch different files.
- Implement controller behavior before demonstration output.
- Stop at each checkpoint and validate the story independently.

### Parallel Opportunities

- Setup skeleton tasks T002-T009 can run in parallel after T001.
- US1 helper tasks T018 and T019 can run in parallel after tests T016-T017.
- US4 tasks T036 and T038 can run in parallel because they touch different files.
- Polish cleanup tasks T040-T045 can run in parallel because they touch different files.

---

## Parallel Example: User Story 1

```text
Task: "T018 [P] [US1] Implement supported position name parsing and whitespace trimming in src/hvac_flap_positions.c"
Task: "T019 [P] [US1] Implement simulated movement outcome for accepted different-position requests in src/hvac_flap_simulation.c"
```

---

## Parallel Example: User Story 4

```text
Task: "T036 [P] [US4] Complete POC documentation with purpose, non-production scope, supported positions, validation behavior, logging behavior, and commands in docs/hvac-flap-controller.md"
Task: "T038 [P] [US4] Ensure demonstration output states this is a learning POC and not a production automotive HVAC controller in src/main.c"
```

---

## Implementation Strategy

### MVP First (User Story 1 Only)

1. Complete Phase 1 setup.
2. Complete Phase 2 foundational controller types, initialization, and build wiring.
3. Complete Phase 3 User Story 1.
4. Stop and validate supported-position movement independently through unit tests and the demo executable.

### Incremental Delivery

1. Add US1 to demonstrate accepted valid flap movement.
2. Add US2 to demonstrate validation and rejected requests.
3. Add US3 to make state and transition history inspectable.
4. Add US4 documentation and POC polish for the learning workflow.

### Validation Commands

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/hvac_flap_demo
```

## Notes

- [P] tasks must not edit the same file as another in-progress parallel task.
- [US1], [US2], [US3], and [US4] labels map directly to the user stories in [spec.md](./spec.md).
- Keep the implementation scoped to one simulated actuator and five supported positions.
- Avoid adding hardware integration, persistent storage, or production automotive safety behavior.

## Phase 8: Convergence

- [X] T048 Add transition-history capacity/overflow handling and tests so accepted requests never change current position without a required transition record, and rejected requests preserve state while recording the failure per FR-011, FR-012, SC-003, and SC-004 (partial)
