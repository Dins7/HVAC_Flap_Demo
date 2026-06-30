#include "hvac_flap_controller.h"

bool hvac_flap_simulate_movement(HvacFlapPosition from_position,
                                 HvacFlapPosition to_position) {
    return from_position != to_position;
}
