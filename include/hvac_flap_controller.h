#ifndef HVAC_FLAP_CONTROLLER_H
#define HVAC_FLAP_CONTROLLER_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HVAC_FLAP_MAX_TRANSITIONS 32
#define HVAC_FLAP_REQUEST_VALUE_SIZE 32

typedef enum {
    HVAC_FLAP_FACE = 0,
    HVAC_FLAP_FACE_FEET,
    HVAC_FLAP_FEET,
    HVAC_FLAP_FEET_DEFROST,
    HVAC_FLAP_DEFROST,
    HVAC_FLAP_POSITION_COUNT
} HvacFlapPosition;

typedef enum {
    HVAC_FLAP_RESULT_ACCEPTED_MOVED = 0,
    HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT,
    HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION,
    HVAC_FLAP_RESULT_REJECTED_NOT_INITIALIZED,
    HVAC_FLAP_RESULT_REJECTED_LOG_FULL
} HvacFlapResult;

typedef struct {
    size_t sequence_number;
    HvacFlapPosition previous_position;
    char requested_value[HVAC_FLAP_REQUEST_VALUE_SIZE];
    HvacFlapPosition resulting_position;
    bool accepted;
    bool movement_performed;
    HvacFlapResult outcome;
} HvacFlapTransitionRecord;

typedef struct {
    HvacFlapPosition current_position;
    bool initialized;
    size_t transition_count;
    HvacFlapTransitionRecord transitions[HVAC_FLAP_MAX_TRANSITIONS];
} HvacFlapController;

bool hvac_flap_position_from_string(const char *value, HvacFlapPosition *position);
const char *hvac_flap_position_to_string(HvacFlapPosition position);
const char *hvac_flap_result_to_string(HvacFlapResult result);

HvacFlapResult hvac_flap_controller_init(HvacFlapController *controller,
                                         HvacFlapPosition initial_position);
HvacFlapResult hvac_flap_controller_request_position(HvacFlapController *controller,
                                                     const char *requested_value);
HvacFlapPosition hvac_flap_controller_current_position(const HvacFlapController *controller);
size_t hvac_flap_controller_transition_count(const HvacFlapController *controller);
const HvacFlapTransitionRecord *hvac_flap_controller_transition_at(
    const HvacFlapController *controller,
    size_t index);

bool hvac_flap_simulate_movement(HvacFlapPosition from_position,
                                 HvacFlapPosition to_position);

#ifdef __cplusplus
}
#endif

#endif
