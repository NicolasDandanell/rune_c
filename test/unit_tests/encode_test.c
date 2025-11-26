#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <assert.h>

#include "version.rune.h"
#include "git_sha.rune.h"

#include "rune_encode.h"

#define RUNE_BUILD_HEADER(packaging, index) (((packaging << 5) & RUNE_PACKAGING_BITS) | (index & RUNE_FIELD_INDEX_BITS))


void beforeEach_encode(void) {

}

void print_buffers(const uint8_t* buffer_1, const uint8_t* buffer_2, size_t buffer_size) {
    // Buffer 1
    // —————————

    printf("> Buffer 1: 0x%02X", buffer_1[0]);
    for (uint32_t i = 1; i < buffer_size; ++i) {
        printf(", 0x%02X", buffer_1[i]);
    }
    printf("\n");

    // Buffer 2
    // —————————

    printf("> Buffer 2: 0x%02X", buffer_2[0]);
    for (uint32_t i = 1; i < buffer_size; ++i) {
        printf(", 0x%02X", buffer_2[i]);
    }
    printf("\n\n");
}

void test_encode_simple_message_I(void) {
    const uint32_t expected_encoded_size = 7;
    const uint8_t comparison_buffer[7] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 1,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x01, 0x02
    };

    // 0xE0,
    // 0x01, 0x02,
    // -
    // 0x23, 0x01, 0x02

    version_t version = {
        .major = 1,
        .minor = 2,
        .patch = 0,
        .pre_release = {
            .stage   = 1,
            .version = 2
        }
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t estimated_encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == estimated_encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    size_t encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    // print_buffers(comparison_buffer, encoded_buffer, encoded_size);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, encoded_size) == 0);
}

void test_encode_simple_message_II(void) {
    const uint32_t expected_encoded_size = 4;
    const uint8_t comparison_buffer[4] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 3), 0x02
    };

    version_t version = {
        .major = 0,
        .minor = 2,
        .patch = 0,
        .pre_release = {
            .stage   = 2,
            .version = 0
        }
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t estimated_encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == estimated_encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    size_t encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, encoded_size) == 0);
}

void test_encoded_size_0(void) {
    const uint32_t expected_encoded_size = 0;
    const uint8_t comparison_buffer[1] = { 0x00 };

    version_t version = VERSION_INIT;

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_size_2(void) {
    const uint32_t expected_encoded_size = 2;
    const uint8_t comparison_buffer[2] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 3), 0x01
    };

    version_t version = {
        .major = 0,
        .minor = 0,
        .patch = 0,
        .pre_release = { 1, 0 }
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_size_4(void) {
    const uint32_t expected_encoded_size = 4;
    const uint8_t comparison_buffer[4] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 0x01,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x01
    };

    version_t version = {
        .major = 1,
        .minor = 0,
        .patch = 1,
        .pre_release = { 0, 0 }
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_size_5(void) {
    const uint32_t expected_encoded_size = 5;
    const uint8_t comparison_buffer[5] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x03,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x00, 0x01
    };

    version_t version = {
        .major = 0,             // 1 (Header) + 1            = 2
        .minor = 0,             // 1 (Header)                = 1
        .patch = 3,             // 1 (Header) + 1            = 2
        .pre_release = { 0, 1 } // 1 (Header) + 1 (Size) + 1 = 3
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_size_6(void) {
    const uint32_t expected_encoded_size = 6;
    const uint8_t comparison_buffer[6] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 0x02,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 0x05,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x03
    };

    version_t version = {
        .major = 2,
        .minor = 5,
        .patch = 3,
        .pre_release = { 0, 0 }
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_size_7(void) {
    const uint32_t expected_encoded_size = 7;
    const uint8_t comparison_buffer[7] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 0x02,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x03,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x00, 0x01
    };

    version_t version = {
        .major = 2,             // 1 (Header) + 1            = 2
        .minor = 0,
        .patch = 3,             // 1 (Header) + 1            = 2
        .pre_release = { 0, 1 } // 1 (Header) + 1 (Size) + 2 = 4
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

// Clearance Tests
// ————————————————

void test_encode_clearance_I() {
    const uint32_t expected_encoded_size = 8;
    const uint8_t comparison_buffer[8] = {
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 0x02,
        RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 1),
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2), 0x03,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0x00, 0x01
    };

    version_t version = {
        .major = 2,             // 1 (Header) + 1            = 2
        .minor = 0,
        .patch = 3,             // 1 (Header) + 1            = 2
        .pre_release = { 0, 1 } // 1 (Header) + 1 (Size) + 2 = 4
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&version, VERSION_DESCRIPTOR, true);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[VERSION_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&version, encoded_buffer, VERSION_OPTIMAL_ENCODED_SIZE, &encoded_size, VERSION_DESCRIPTOR, true);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

// Array Tests
// ————————————

void test_encoded_array_size_0() {
    const uint32_t expected_encoded_size = 0;
    const uint8_t comparison_buffer[1] = { 0x00 };

    git_sha_t git_sha = {
        .sha = { 0 },
        .committer = { 0 },
        .dirty = false
    };

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&git_sha, GIT_SHA_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[GIT_SHA_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&git_sha, encoded_buffer, GIT_SHA_OPTIMAL_ENCODED_SIZE, &encoded_size, GIT_SHA_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_array_size_13() {
    const uint32_t expected_encoded_size = 13;
    const uint8_t comparison_buffer[13] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x09, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 0x01
    };

    git_sha_t git_sha = {
        .sha = { 0 },
        .committer = { 0 },
        .dirty = false
    };

    memset(&git_sha.sha, 0x01, 9);
    memset(&git_sha.committer, 0x01, 1);

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&git_sha, GIT_SHA_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[GIT_SHA_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&git_sha, encoded_buffer, GIT_SHA_OPTIMAL_ENCODED_SIZE, &encoded_size, GIT_SHA_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}

void test_encoded_array_size_281() {
    const uint32_t expected_encoded_size = 281;
    const uint8_t comparison_buffer[281] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 0x14,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03,

        RUNE_BUILD_HEADER(RUNE_ARRAY_SHORT, 1), 0x00, 0x01,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    };

    git_sha_t git_sha = {
        .sha = { 0 },
        .committer = { 0 },
        .dirty = false
    };

    // Populate Sha
    for (uint32_t i = 0; i < 20; ++i) {
        git_sha.sha[i] = (i % 16);
    }

    // Populate Committer
    for (uint32_t i = 0; i < 256; ++i) {
        git_sha.committer[i] = (i % 16);
    }

    // Test encoding size estimate
    // ————————————————————————————

    size_t encoded_size = rune_encoded_size((uint8_t*)&git_sha, GIT_SHA_DESCRIPTOR, false);

    assert(expected_encoded_size == encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[GIT_SHA_OPTIMAL_ENCODED_SIZE] = { 0 };

    encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&git_sha, encoded_buffer, GIT_SHA_OPTIMAL_ENCODED_SIZE, &encoded_size, GIT_SHA_DESCRIPTOR, false);

    for (size_t i = 0; i < expected_encoded_size; ++i) {
        if (comparison_buffer[i] != encoded_buffer[i]) {
            printf("Got a buffer difference at index %zu! Values were %u and %u\n", i, comparison_buffer[i], encoded_buffer[i]);
        }
    }

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, expected_encoded_size) == 0);
}
