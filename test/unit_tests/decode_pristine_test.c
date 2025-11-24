#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <assert.h>

#include "rune_decode.h"

#include "version.rune.h"
#include "git_sha.rune.h"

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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0x01);
    assert(resulting_version.pre_release.version == 0x02);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0x01);
    assert(resulting_version.pre_release.version == 0x02);
}

// Bool packaging at end of message & bool packaging on array field
void test_rune_decode_pristine_bool_on_array(void) {
    const size_t message_size = 4;
    const uint8_t test_message[4] = {
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 0),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 3),
    };

    version_t resulting_version = VERSION_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0x01);
    assert(resulting_version.pre_release.version == 0x00);
}

// Array test I
void test_rune_decode_pristine_long_array_I(void) {
    const size_t message_size = 10;
    const uint8_t test_message[10] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_LONG, 0), 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 2),
    };

    uint8_t test_value[8] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 8) == 0);
    assert(resulting_git_sha.dirty == true);
}

// Array test II
void test_rune_decode_pristine_long_array_II(void) {
    const size_t message_size = 13;
    const uint8_t test_message[13] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 2),
    };

    uint8_t test_value[10] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 10) == 0);
    assert(resulting_git_sha.dirty == true);
}

// Ignore unknown field
void test_rune_decode_pristine_ignore_unknown_I(void) {
    const size_t message_size = 14;
    const uint8_t test_message[14] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 1),
        RUNE_BUILD_HEADER(RUNE_BOOLEAN_TRUE, 2),
    };

    uint8_t test_value[10] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 10) == 0);
    assert(resulting_git_sha.dirty == true);
}

// Ignore unknown field
void test_rune_decode_pristine_ignore_unknown_II(void) {
    const size_t message_size = 24;
    const uint8_t test_message[24] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 1), 0x08, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x01
    };

    uint8_t test_value[10] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 10) == 0);
    assert(resulting_git_sha.dirty == true);
}

// Stop parsing at unknown field
void test_rune_decode_pristine_stop_at_unknown(void){
    const size_t message_size = 24;
    const uint8_t test_message[24] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x01,
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 3), 0x08, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    };

    uint8_t test_value[10] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 10) == 0);
    assert(resulting_git_sha.dirty == true);
}

// Null terminated message
void test_rune_decode_pristine_null_terminated(void){
    const size_t message_size = 20;
    const uint8_t test_message[20] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x0A, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    uint8_t test_value[10] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A };

    git_sha_t resulting_git_sha = GIT_SHA_INIT;

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_git_sha, GIT_SHA_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(resulting_git_sha.sha, test_value, 10) == 0);
    assert(resulting_git_sha.dirty == true);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_MESSAGE_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 0);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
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

    rune_status_t status = rune_decode_pristine(test_message, message_size, (uint8_t*)&resulting_version, VERSION_DESCRIPTOR);

    assert(status == RUNE_OUT_OF_FIELD_BOUNDS);
    assert(resulting_version.major == 1);
    assert(resulting_version.minor == 2);
    assert(resulting_version.patch == 0);
    assert(resulting_version.pre_release.stage == 0);
    assert(resulting_version.pre_release.version == 0);
}
