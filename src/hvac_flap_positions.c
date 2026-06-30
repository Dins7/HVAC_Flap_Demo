#include "hvac_flap_controller.h"

#include <ctype.h>
#include <string.h>

typedef struct {
    HvacFlapPosition position;
    const char *name;
} HvacFlapPositionName;

static const HvacFlapPositionName kPositionNames[] = {
    {HVAC_FLAP_FACE, "FACE"},
    {HVAC_FLAP_FACE_FEET, "FACE_FEET"},
    {HVAC_FLAP_FEET, "FEET"},
    {HVAC_FLAP_FEET_DEFROST, "FEET_DEFROST"},
    {HVAC_FLAP_DEFROST, "DEFROST"},
};

static bool trim_request_value(const char *value,
                               char *buffer,
                               size_t buffer_size) {
    if (value == NULL || buffer == NULL || buffer_size == 0U) {
        return false;
    }

    const unsigned char *start = (const unsigned char *)value;
    while (*start != '\0' && isspace(*start)) {
        ++start;
    }

    const unsigned char *end = start + strlen((const char *)start);
    while (end > start && isspace(*(end - 1))) {
        --end;
    }

    const size_t length = (size_t)(end - start);
    if (length == 0U || length >= buffer_size) {
        return false;
    }

    memcpy(buffer, start, length);
    buffer[length] = '\0';
    return true;
}

bool hvac_flap_position_from_string(const char *value, HvacFlapPosition *position) {
    char trimmed[HVAC_FLAP_REQUEST_VALUE_SIZE];
    if (position == NULL || !trim_request_value(value, trimmed, sizeof(trimmed))) {
        return false;
    }

    for (size_t i = 0U; i < sizeof(kPositionNames) / sizeof(kPositionNames[0]); ++i) {
        if (strcmp(trimmed, kPositionNames[i].name) == 0) {
            *position = kPositionNames[i].position;
            return true;
        }
    }

    return false;
}

const char *hvac_flap_position_to_string(HvacFlapPosition position) {
    for (size_t i = 0U; i < sizeof(kPositionNames) / sizeof(kPositionNames[0]); ++i) {
        if (kPositionNames[i].position == position) {
            return kPositionNames[i].name;
        }
    }

    return "UNKNOWN";
}

const char *hvac_flap_result_to_string(HvacFlapResult result) {
    switch (result) {
    case HVAC_FLAP_RESULT_ACCEPTED_MOVED:
        return "accepted-moved";
    case HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT:
        return "accepted-already-current";
    case HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION:
        return "rejected-invalid-position";
    case HVAC_FLAP_RESULT_REJECTED_NOT_INITIALIZED:
        return "rejected-not-initialized";
    case HVAC_FLAP_RESULT_REJECTED_LOG_FULL:
        return "rejected-log-full";
    default:
        return "unknown";
    }
}
