#include "hvac_flap_controller.h"

#include <stdio.h>

static void print_request(HvacFlapController *controller, const char *request) {
    const HvacFlapResult result =
        hvac_flap_controller_request_position(controller, request);
    printf("request=%s result=%s current=%s\n",
           request,
           hvac_flap_result_to_string(result),
           hvac_flap_position_to_string(
               hvac_flap_controller_current_position(controller)));
}

static void print_transition_history(const HvacFlapController *controller) {
    puts("transition-history:");
    const size_t count = hvac_flap_controller_transition_count(controller);
    for (size_t i = 0U; i < count; ++i) {
        const HvacFlapTransitionRecord *record =
            hvac_flap_controller_transition_at(controller, i);
        if (record == NULL) {
            continue;
        }
        printf("%zu previous=%s requested=%s resulting=%s accepted=%s movement=%s outcome=%s\n",
               record->sequence_number,
               hvac_flap_position_to_string(record->previous_position),
               record->requested_value,
               hvac_flap_position_to_string(record->resulting_position),
               record->accepted ? "true" : "false",
               record->movement_performed ? "true" : "false",
               hvac_flap_result_to_string(record->outcome));
    }
}

int main(void) {
    puts("HVAC flap controller learning POC - not a production automotive HVAC controller.");

    HvacFlapController controller;
    HvacFlapResult init_result =
        hvac_flap_controller_init(&controller, HVAC_FLAP_FACE);
    if (init_result == HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION) {
        fputs("failed to initialize controller\n", stderr);
        return 1;
    }

    printf("initial=%s\n",
           hvac_flap_position_to_string(
               hvac_flap_controller_current_position(&controller)));

    print_request(&controller, "FACE");
    print_request(&controller, "FACE_FEET");
    print_request(&controller, "FEET");
    print_request(&controller, "FEET_DEFROST");
    print_request(&controller, "DEFROST");
    print_request(&controller, "SIDE");

    printf("final=%s\n",
           hvac_flap_position_to_string(
               hvac_flap_controller_current_position(&controller)));
    print_transition_history(&controller);

    return 0;
}
