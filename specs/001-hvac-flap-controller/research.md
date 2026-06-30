# Phase 0 Research: HVAC Flap Controller

## Decision: Use C17 for the POC implementation

**Rationale**: The high-level requirements explicitly call for a modular C architecture. C17 is widely available on developer workstations and gives the POC a stable baseline without depending on newer compiler support.

**Alternatives considered**: C99 was rejected because C17 is a more current conservative baseline. C23 was rejected because availability is less consistent across local toolchains.

## Decision: Use CMake and CTest for build and test orchestration

**Rationale**: The POC needs repeatable build and unit-test commands for the Spec Kit workflow. CMake and CTest provide a common cross-platform workflow while keeping runtime code dependency-free.

**Alternatives considered**: A hand-written Makefile was rejected because it gives less consistent test orchestration across platforms. A third-party unit-test framework was rejected because the scope is small enough for a focused C test executable.

## Decision: Keep controller state and transition history in memory

**Rationale**: The feature is a local learning demonstration, not a production controller. In-memory state is enough to validate current-position reporting, invalid-request rejection, and ordered transition logging.

**Alternatives considered**: File-based logging was rejected because persistence is not required by the specification and would add cleanup and ordering concerns. Database storage was rejected as out of scope.

## Decision: Provide both a small public C interface and a demonstration CLI

**Rationale**: A public interface makes unit tests and modularity clear, while a CLI provides a simple way for a learner to run and observe the POC end to end.

**Alternatives considered**: A CLI-only program was rejected because it would make controller behavior harder to unit test in isolation. A library-only implementation was rejected because the feature needs an easy demonstration path.

## Decision: Validate position names as exact symbolic values after trimming surrounding whitespace

**Rationale**: The specification assumes exact symbolic values and explicitly treats unsupported casing as invalid unless later clarified. Trimming whitespace provides a practical user-facing default while preserving strict validation.

**Alternatives considered**: Case-insensitive matching was rejected because it expands accepted inputs beyond the current spec. Rejecting whitespace-padded valid values was rejected because it is unnecessarily brittle for a POC demonstration.

## Decision: Use deterministic transition records with sequence numbers

**Rationale**: Ordered records are required for demonstration and unit-test verification. Sequence numbers avoid relying on clocks and keep expected test output stable.

**Alternatives considered**: Timestamp-based logging was rejected because timing is not part of the feature and makes tests less deterministic. Unstructured console-only logs were rejected because they are harder to inspect programmatically.

