# Controller Interface Contract: HVAC Flap Controller

## Purpose

Define the behavior expected from the POC controller interface and demonstration CLI. This contract is implementation-guiding and testable, without requiring production hardware or automotive integration.

## Supported Position Symbols

The interface accepts exactly these position symbols after trimming surrounding whitespace:

- `FACE`
- `FACE_FEET`
- `FEET`
- `FEET_DEFROST`
- `DEFROST`

All other values are invalid, including empty values, missing values, malformed values, plausible unsupported HVAC modes, and differently cased values.

## Public Controller Operations

### Initialize Controller

**Input**: One supported initial flap position.

**Success result**:

- Controller becomes ready to accept requests.
- Current position equals the initial position.
- Transition history is empty or contains only an explicit initialization record, as chosen during implementation.

**Failure result**:

- Unsupported initial positions are rejected.
- Controller does not enter a ready state with an invalid current position.

### Request Position

**Input**: A requested position value.

**Success result for valid different position**:

- Request is accepted.
- Simulated movement is performed.
- Current position becomes the requested position.
- A transition record is appended with previous position, requested value, resulting position, accepted outcome, and movement performed.

**Success result for valid same position**:

- Request is accepted.
- Current position remains unchanged.
- No simulated movement is required.
- A transition record is appended with previous position, requested value, resulting position, accepted outcome, and no movement performed.

**Failure result for invalid position**:

- Request is rejected.
- Current position remains unchanged.
- A transition record is appended with previous position, rejected value, resulting position, and rejected outcome.

### Get Current Position

**Input**: None.

**Result**: Returns the current supported flap position.

### Get Transition History

**Input**: None.

**Result**: Returns transition records in chronological order for the current run.

## Demonstration CLI Contract

The demonstration entry point must provide a local way to:

- Run a predefined sequence covering all five supported positions.
- Submit at least one invalid request and show that state is preserved.
- Print the final current position.
- Print ordered transition records.
- Exit with success only when the demonstration sequence completes as expected.

## Error Handling Expectations

- Invalid requests must return a clear failure outcome.
- Invalid requests must not terminate the entire demonstration unexpectedly.
- Error output must identify the rejected value and the preserved current position.

