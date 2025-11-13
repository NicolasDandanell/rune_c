#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <assert.h>

#include "rune_decode.h"
#include "version.rune.h"

void beforeEach_decode(void) {

}

#define RUNE_BUILD_HEADER(packaging, index) ((packaging << 5) & RUNE_PACKAGING_BITS | (index & RUNE_FIELD_INDEX_BITS))

// Positive Tests
// ———————————————

// Simple Decode
void test_rune_decode_pristine_simple(void) {
    const size_t message_size = 6;
    const uint8_t test_message[6] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x01, 0x02
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0x01);
    assert(resulting_version.pre_release[1] == 0x02);
}

// Allow larger array size indicator, as long as value still fits
void test_rune_decode_pristine_array_size_mismatch_allowance(void) {
    const size_t message_size = 10;
    const uint8_t test_message[10] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_ARRAY_LARGE, 3), 0x02, 0x00, 0x00, 0x00, 0x01, 0x02
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0x01);
    assert(resulting_version.pre_release[1] == 0x02);
}

// Bool packaging at end of message & bool packaging on array field
void test_rune_decode_pristine_bool_on_array(void) {
    const size_t message_size = 10;
    const uint8_t test_message[10] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 3),
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0x01);
    assert(resulting_version.pre_release[1] == 0x00);
}

// Negative Tests
// ———————————————

// Primitive past message bounds
void test_rune_decode_pristine_primitive_outside_message_bounds(void) {
    const size_t message_size = 6;
    const uint8_t test_message[8] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_INT, 3), 0x01, 0x02, 0x00, 0x00
    };


    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}

// Array past message bounds I
void test_rune_decode_pristine_array_outside_message_bounds_I(void) {
    const size_t message_size = 6;
    const uint8_t test_message[8] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_ARRAY_SHORT, 3), 0x02, 0x00, 0x01, 0x02,
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}

// Array past message bounds II
void test_rune_decode_pristine_array_outside_message_bounds_II(void) {
    const size_t message_size = 6;
    const uint8_t test_message[9] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 3), 0x02, 0x01, 0x02
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    printf(">>> Status was: %u\n", status);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}

// Primitive past field bounds
void test_rune_decode_pristine_primitive_outside_field_bounds(void) {
    const size_t message_size = 7;
    const uint8_t test_message[7] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 1), 2, 0,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x01, 0x02
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 0);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}

// Array past field bounds I
void test_rune_decode_pristine_array_outside_field_bounds_I(void) {
    const size_t message_size = 8;
    const uint8_t test_message[8] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_INT, 3), 0x01, 0x02, 0x00, 0x00
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}

// Array past field bounds II
void test_rune_decode_pristine_array_outside_field_bounds_II(void) {
    const size_t message_size = 8;
    const uint8_t test_message[8] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 3), 0x03, 0x01, 0x02, 0x00
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = decode_message_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release[0] == 0);
    assert(resulting_version.pre_release[1] == 0);
}
