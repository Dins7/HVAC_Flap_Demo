# Data Model: HVAC Flap Controller

## Flap Position

Represents one supported target or current outlet mode for the single simulated HVAC flap actuator.

### Values

- `FACE`
- `FACE_FEET`
- `FEET`
- `FEET_DEFROST`
- `DEFROST`

### Validation Rules

- The value is valid only when it matches one of the five supported symbolic names after trimming surrounding whitespace.
- Empty, missing, malformed, differently cased, or otherwise unsupported values are invalid.

## Position Request

Represents a user's attempt to move the flap to a named position.

### Fields

- `requested_value`: The raw or normalized requested symbolic position value.
- `accepted`: Whether the request matched a supported flap position.
- `result`: A success or failure outcome visible to the caller.

### Relationships

- A valid Position Request targets one Flap Position.
- Every Position Request creates one Transition Record.
- An invalid Position Request must not change Actuator State.

## Actuator State

Represents the current known state of the one simulated actuator.

### Fields

- `current_position`: The current supported Flap Position.
- `initialized`: Whether the controller is ready to accept requests.
- `transition_count`: Number of transition records produced during the current run.

### Validation Rules

- `current_position` must always be one of the supported Flap Position values.
- The controller must initialize to a known supported position before accepting requests.
- Rejected requests preserve `current_position`.

## Transition Record

Represents an auditable outcome for an accepted or rejected request.

### Fields

- `sequence_number`: Monotonic order of the record during the current run.
- `previous_position`: Current position before the request was processed.
- `requested_value`: Requested symbolic value, including invalid values when rejected.
- `resulting_position`: Current position after processing.
- `accepted`: Whether the request was accepted.
- `movement_performed`: Whether simulated movement was required.
- `outcome`: Human-readable outcome such as accepted, rejected, or already-current.

### Validation Rules

- Every accepted request creates a record.
- Every rejected request creates a record.
- For rejected requests, `previous_position` and `resulting_position` must match.
- For same-position accepted requests, `movement_performed` must be false and `resulting_position` must match `previous_position`.
- Records must preserve request order.

## State Transitions

```text
Initialized at known supported position
  -> Valid different position request
       -> Simulate movement
       -> Update current position
       -> Record accepted transition

Initialized at known supported position
  -> Valid same position request
       -> Keep current position
       -> Record accepted no-op

Initialized at known supported position
  -> Invalid request
       -> Keep current position
       -> Record rejected request
```

