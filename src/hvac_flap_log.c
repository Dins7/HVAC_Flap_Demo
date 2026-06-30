#include "hvac_flap_controller.h"

#include <string.h>

static void copy_requested_value(char destination[HVAC_FLAP_REQUEST_VALUE_SIZE],
                                 const char *requested_value) {
    if (requested_value == NULL) {
        destination[0] = '\0';
        return;
    }

    strncpy(destination, requested_value, HVAC_FLAP_REQUEST_VALUE_SIZE - 1U);
    destination[HVAC_FLAP_REQUEST_VALUE_SIZE - 1U] = '\0';
}

bool hvac_flap_log_append(HvacFlapController *controller,
                          HvacFlapPosition previous_position,
                          const char *requested_value,
                          HvacFlapPosition resulting_position,
                          bool accepted,
                          bool movement_performed,
                          HvacFlapResult outcome) {
    if (controller == NULL ||
        controller->transition_count >= HVAC_FLAP_MAX_TRANSITIONS) {
        return false;
    }

    HvacFlapTransitionRecord *record =
        &controller->transitions[controller->transition_count];
    record->sequence_number = controller->transition_count + 1U;
    record->previous_position = previous_position;
    copy_requested_value(record->requested_value, requested_value);
    record->resulting_position = resulting_position;
    record->accepted = accepted;
    record->movement_performed = movement_performed;
    record->outcome = outcome;
    controller->transition_count++;

    return true;
}

bool hvac_flap_log_has_capacity(const HvacFlapController *controller) {
    return controller != NULL &&
           controller->transition_count < HVAC_FLAP_MAX_TRANSITIONS;
}
