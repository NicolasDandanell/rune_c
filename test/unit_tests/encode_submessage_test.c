#include "rune_encode.h"

#include "release.rune.h"

void beforeEach_encode_submessage(void) {

}

void test_encode_simple_submessage_no_clearance(void) {
    const uint32_t expected_encoded_size = 23;
    const uint8_t comparison_buffer[23] = {
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 1), 7,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 1,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 1, 2,

        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 2), 12,
            RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 10, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD
    };

    release_t release = {
        .signature = { 0 },
        .version = {
            .major = 1,
            .minor = 2,
            .patch = 0,
            .pre_release = {
                .stage   = 1,
                .version = 2
            }
        },
        .git_sha = {
            .sha = { 0 },
            .committer = { 0 },
            .dirty = false
        }
    };

    memset(release.git_sha.sha, 0xAD, 10);

    // Test encoding size estimate
    // ————————————————————————————

    size_t estimated_encoded_size = rune_encoded_size((uint8_t*)&release, RELEASE_DESCRIPTOR, false);

    assert(expected_encoded_size == estimated_encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[RELEASE_OPTIMAL_ENCODED_SIZE] = { 0 };

    size_t encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&release, encoded_buffer, RELEASE_OPTIMAL_ENCODED_SIZE, &encoded_size, RELEASE_DESCRIPTOR, false);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, encoded_size) == 0);
}

void test_encode_simple_submessage_with_clearance(void) {
    const uint32_t expected_encoded_size = 26;
    const uint8_t comparison_buffer[26] = {
        // 11
        RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 0),

        // 9
        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_LONG, 1),
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 1,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
            RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 2),
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 1, 2,

        // 16
        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 2), 14,
            RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 0), 10, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD, 0xAD,
            RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 1),
            RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 2)
    };

    release_t release = {
        .signature = { 0 },
        .version = {
            .major = 1,
            .minor = 2,
            .patch = 0,
            .pre_release = {
                .stage   = 1,
                .version = 2
            }
        },
        .git_sha = {
            .sha = { 0 },
            .committer = { 0 },
            .dirty = false
        }
    };

    memset(release.git_sha.sha, 0xAD, 10);

    // Test encoding size estimate
    // ————————————————————————————

    size_t estimated_encoded_size = rune_encoded_size((uint8_t*)&release, RELEASE_DESCRIPTOR, true);

    assert(expected_encoded_size == estimated_encoded_size);

    // Test encoding
    // ——————————————

    uint8_t encoded_buffer[RELEASE_OPTIMAL_ENCODED_SIZE] = { 0 };

    size_t encoded_size = 0;

    rune_status_t status = rune_encode((uint8_t*)&release, encoded_buffer, RELEASE_OPTIMAL_ENCODED_SIZE, &encoded_size, RELEASE_DESCRIPTOR, true);

    assert(RUNE_SUCCESS == status);
    assert(expected_encoded_size == encoded_size);
    assert(memcmp(comparison_buffer, encoded_buffer, encoded_size) == 0);
}
