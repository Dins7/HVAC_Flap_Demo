#include "hvac_flap_controller.h"

#include <string.h>

bool hvac_flap_log_append(HvacFlapController *controller,
                          HvacFlapPosition previous_position,
                          const char *requested_value,
                          HvacFlapPosition resulting_position,
                          bool accepted,
                          bool movement_performed,
                          HvacFlapResult outcome);
bool hvac_flap_log_has_capacity(const HvacFlapController *controller);

static bool is_supported_position(HvacFlapPosition position) {
    return position >= HVAC_FLAP_FACE && position < HVAC_FLAP_POSITION_COUNT;
}

HvacFlapResult hvac_flap_controller_init(HvacFlapController *controller,
                                         HvacFlapPosition initial_position) {
    if (controller == NULL || !is_supported_position(initial_position)) {
        return HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION;
    }

    memset(controller, 0, sizeof(*controller));
    controller->current_position = initial_position;
    controller->initialized = true;
    controller->transition_count = 0U;

    return HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT;
}

HvacFlapResult hvac_flap_controller_request_position(HvacFlapController *controller,
                                                     const char *requested_value) {
    if (controller == NULL || !controller->initialized) {
        return HVAC_FLAP_RESULT_REJECTED_NOT_INITIALIZED;
    }
    if (!hvac_flap_log_has_capacity(controller)) {
        return HVAC_FLAP_RESULT_REJECTED_LOG_FULL;
    }

    const HvacFlapPosition previous_position = controller->current_position;
    HvacFlapPosition requested_position = HVAC_FLAP_FACE;

    if (!hvac_flap_position_from_string(requested_value, &requested_position)) {
        (void)hvac_flap_log_append(controller,
                                   previous_position,
                                   requested_value,
                                   previous_position,
                                   false,
                                   false,
                                   HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION);
        return HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION;
    }

    const bool movement_performed =
        hvac_flap_simulate_movement(previous_position, requested_position);
    const HvacFlapResult result = movement_performed
                                      ? HVAC_FLAP_RESULT_ACCEPTED_MOVED
                                      : HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT;

    const bool logged = hvac_flap_log_append(controller,
                                             previous_position,
                                             requested_value,
                                             requested_position,
                                             true,
                                             movement_performed,
                                             result);
    if (!logged) {
        return HVAC_FLAP_RESULT_REJECTED_LOG_FULL;
    }

    if (movement_performed) {
        controller->current_position = requested_position;
    }
    return result;
}

HvacFlapPosition hvac_flap_controller_current_position(const HvacFlapController *controller) {
    if (controller == NULL || !controller->initialized) {
        return HVAC_FLAP_FACE;
    }

    return controller->current_position;
}

size_t hvac_flap_controller_transition_count(const HvacFlapController *controller) {
    if (controller == NULL || !controller->initialized) {
        return 0U;
    }

    return controller->transition_count;
}

const HvacFlapTransitionRecord *hvac_flap_controller_transition_at(
    const HvacFlapController *controller,
    size_t index) {
    if (controller == NULL || !controller->initialized ||
        index >= controller->transition_count) {
        return NULL;
    }

    return &controller->transitions[index];
}
