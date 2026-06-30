#include "hvac_flap_controller.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASSERT_TRUE(condition)                                                   \
    do {                                                                         \
        if (!(condition)) {                                                       \
            fprintf(stderr, "Assertion failed at %s:%d: %s\n", __FILE__,       \
                    __LINE__, #condition);                                       \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

#define ASSERT_EQ_INT(expected, actual)                                           \
    do {                                                                         \
        int expected_value = (int)(expected);                                     \
        int actual_value = (int)(actual);                                         \
        if (expected_value != actual_value) {                                     \
            fprintf(stderr,                                                       \
                    "Assertion failed at %s:%d: expected %d, got %d\n",        \
                    __FILE__, __LINE__, expected_value, actual_value);            \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

#define ASSERT_EQ_SIZE(expected, actual)                                          \
    do {                                                                         \
        size_t expected_value = (size_t)(expected);                               \
        size_t actual_value = (size_t)(actual);                                   \
        if (expected_value != actual_value) {                                     \
            fprintf(stderr,                                                       \
                    "Assertion failed at %s:%d: expected %zu, got %zu\n",      \
                    __FILE__, __LINE__, expected_value, actual_value);            \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

#define ASSERT_STREQ(expected, actual)                                            \
    do {                                                                         \
        if (strcmp((expected), (actual)) != 0) {                                  \
            fprintf(stderr,                                                       \
                    "Assertion failed at %s:%d: expected %s, got %s\n",        \
                    __FILE__, __LINE__, (expected), (actual));                    \
            exit(1);                                                             \
        }                                                                        \
    } while (0)

static HvacFlapController initialized_controller(HvacFlapPosition initial) {
    HvacFlapController controller;
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT,
                  hvac_flap_controller_init(&controller, initial));
    return controller;
}

static void test_all_supported_positions_update_current_position(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    const struct {
        const char *request;
        HvacFlapPosition position;
    } cases[] = {
        {"FACE", HVAC_FLAP_FACE},
        {"FACE_FEET", HVAC_FLAP_FACE_FEET},
        {"FEET", HVAC_FLAP_FEET},
        {"FEET_DEFROST", HVAC_FLAP_FEET_DEFROST},
        {"DEFROST", HVAC_FLAP_DEFROST},
    };

    for (size_t i = 0U; i < sizeof(cases) / sizeof(cases[0]); ++i) {
        const HvacFlapResult result =
            hvac_flap_controller_request_position(&controller, cases[i].request);
        ASSERT_TRUE(result == HVAC_FLAP_RESULT_ACCEPTED_MOVED ||
                    result == HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT);
        ASSERT_EQ_INT(cases[i].position,
                      hvac_flap_controller_current_position(&controller));
    }

    ASSERT_EQ_SIZE(5U, hvac_flap_controller_transition_count(&controller));
}

static void test_same_position_request_is_accepted_noop(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FEET);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT,
                  hvac_flap_controller_request_position(&controller, "FEET"));
    ASSERT_EQ_INT(HVAC_FLAP_FEET,
                  hvac_flap_controller_current_position(&controller));
    ASSERT_EQ_SIZE(1U, hvac_flap_controller_transition_count(&controller));

    const HvacFlapTransitionRecord *record =
        hvac_flap_controller_transition_at(&controller, 0U);
    ASSERT_TRUE(record != NULL);
    ASSERT_TRUE(record->accepted);
    ASSERT_TRUE(!record->movement_performed);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT, record->outcome);
}

static void test_whitespace_is_trimmed_and_case_is_rejected(void) {
    HvacFlapPosition position = HVAC_FLAP_FACE;
    ASSERT_TRUE(hvac_flap_position_from_string("  DEFROST  ", &position));
    ASSERT_EQ_INT(HVAC_FLAP_DEFROST, position);
    ASSERT_TRUE(!hvac_flap_position_from_string("defrost", &position));
}

static void test_invalid_requests_are_rejected_and_preserve_state(void) {
    const char *invalid_requests[] = {"SIDE", "", "   ", "FEET-DEFROST",
                                      "face", NULL};

    for (size_t i = 0U; i < sizeof(invalid_requests) / sizeof(invalid_requests[0]);
         ++i) {
        HvacFlapController controller = initialized_controller(HVAC_FLAP_FEET);
        ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION,
                      hvac_flap_controller_request_position(&controller,
                                                            invalid_requests[i]));
        ASSERT_EQ_INT(HVAC_FLAP_FEET,
                      hvac_flap_controller_current_position(&controller));
        ASSERT_EQ_SIZE(1U, hvac_flap_controller_transition_count(&controller));

        const HvacFlapTransitionRecord *record =
            hvac_flap_controller_transition_at(&controller, 0U);
        ASSERT_TRUE(record != NULL);
        ASSERT_TRUE(!record->accepted);
        ASSERT_TRUE(!record->movement_performed);
        ASSERT_EQ_INT(HVAC_FLAP_FEET, record->previous_position);
        ASSERT_EQ_INT(HVAC_FLAP_FEET, record->resulting_position);
        ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION, record->outcome);
    }
}

static void test_current_position_after_mixed_sequence(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_MOVED,
                  hvac_flap_controller_request_position(&controller, "FEET"));
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION,
                  hvac_flap_controller_request_position(&controller, "SIDE"));
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_MOVED,
                  hvac_flap_controller_request_position(&controller, "DEFROST"));

    ASSERT_EQ_INT(HVAC_FLAP_DEFROST,
                  hvac_flap_controller_current_position(&controller));
}

static void test_transition_history_is_chronological_and_complete(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_MOVED,
                  hvac_flap_controller_request_position(&controller, "FEET"));
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION,
                  hvac_flap_controller_request_position(&controller, "SIDE"));
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT,
                  hvac_flap_controller_request_position(&controller, "FEET"));

    ASSERT_EQ_SIZE(3U, hvac_flap_controller_transition_count(&controller));

    const HvacFlapTransitionRecord *first =
        hvac_flap_controller_transition_at(&controller, 0U);
    const HvacFlapTransitionRecord *second =
        hvac_flap_controller_transition_at(&controller, 1U);
    const HvacFlapTransitionRecord *third =
        hvac_flap_controller_transition_at(&controller, 2U);

    ASSERT_TRUE(first != NULL);
    ASSERT_TRUE(second != NULL);
    ASSERT_TRUE(third != NULL);
    ASSERT_EQ_SIZE(1U, first->sequence_number);
    ASSERT_EQ_SIZE(2U, second->sequence_number);
    ASSERT_EQ_SIZE(3U, third->sequence_number);
    ASSERT_TRUE(first->accepted);
    ASSERT_TRUE(!second->accepted);
    ASSERT_TRUE(third->accepted);
    ASSERT_STREQ("FEET", first->requested_value);
    ASSERT_STREQ("SIDE", second->requested_value);
    ASSERT_STREQ("FEET", third->requested_value);
}

static void fill_transition_history(HvacFlapController *controller) {
    for (size_t i = 0U; i < HVAC_FLAP_MAX_TRANSITIONS; ++i) {
        const char *request = (i % 2U == 0U) ? "FEET" : "FACE";
        const HvacFlapResult result =
            hvac_flap_controller_request_position(controller, request);
        ASSERT_TRUE(result == HVAC_FLAP_RESULT_ACCEPTED_MOVED ||
                    result == HVAC_FLAP_RESULT_ACCEPTED_ALREADY_CURRENT);
    }
    ASSERT_EQ_SIZE(HVAC_FLAP_MAX_TRANSITIONS,
                   hvac_flap_controller_transition_count(controller));
}

static void test_full_transition_history_rejects_valid_request_without_state_change(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    fill_transition_history(&controller);
    ASSERT_EQ_INT(HVAC_FLAP_FACE,
                  hvac_flap_controller_current_position(&controller));

    ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_LOG_FULL,
                  hvac_flap_controller_request_position(&controller, "DEFROST"));
    ASSERT_EQ_INT(HVAC_FLAP_FACE,
                  hvac_flap_controller_current_position(&controller));
    ASSERT_EQ_SIZE(HVAC_FLAP_MAX_TRANSITIONS,
                   hvac_flap_controller_transition_count(&controller));
}

static void test_final_transition_slot_records_invalid_request_and_preserves_state(void) {
    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    for (size_t i = 0U; i < HVAC_FLAP_MAX_TRANSITIONS - 1U; ++i) {
        const char *request = (i % 2U == 0U) ? "FEET" : "FACE";
        ASSERT_EQ_INT(HVAC_FLAP_RESULT_ACCEPTED_MOVED,
                      hvac_flap_controller_request_position(&controller, request));
    }

    const HvacFlapPosition previous_position =
        hvac_flap_controller_current_position(&controller);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION,
                  hvac_flap_controller_request_position(&controller, "SIDE"));
    ASSERT_EQ_INT(previous_position,
                  hvac_flap_controller_current_position(&controller));
    ASSERT_EQ_SIZE(HVAC_FLAP_MAX_TRANSITIONS,
                   hvac_flap_controller_transition_count(&controller));

    const HvacFlapTransitionRecord *record =
        hvac_flap_controller_transition_at(&controller,
                                           HVAC_FLAP_MAX_TRANSITIONS - 1U);
    ASSERT_TRUE(record != NULL);
    ASSERT_TRUE(!record->accepted);
    ASSERT_TRUE(!record->movement_performed);
    ASSERT_EQ_INT(previous_position, record->previous_position);
    ASSERT_EQ_INT(previous_position, record->resulting_position);
    ASSERT_STREQ("SIDE", record->requested_value);
    ASSERT_EQ_INT(HVAC_FLAP_RESULT_REJECTED_INVALID_POSITION, record->outcome);
}

static void test_documented_edge_cases(void) {
    test_same_position_request_is_accepted_noop();
    test_whitespace_is_trimmed_and_case_is_rejected();
    test_invalid_requests_are_rejected_and_preserve_state();
    test_transition_history_is_chronological_and_complete();
    test_full_transition_history_rejects_valid_request_without_state_change();
    test_final_transition_slot_records_invalid_request_and_preserves_state();

    HvacFlapController controller = initialized_controller(HVAC_FLAP_FACE);
    ASSERT_EQ_SIZE(0U, hvac_flap_controller_transition_count(&controller));
}

int main(void) {
    test_all_supported_positions_update_current_position();
    test_same_position_request_is_accepted_noop();
    test_whitespace_is_trimmed_and_case_is_rejected();
    test_invalid_requests_are_rejected_and_preserve_state();
    test_current_position_after_mixed_sequence();
    test_transition_history_is_chronological_and_complete();
    test_full_transition_history_rejects_valid_request_without_state_change();
    test_final_transition_slot_records_invalid_request_and_preserves_state();
    test_documented_edge_cases();

    puts("All HVAC flap controller unit tests passed.");
    return 0;
}
