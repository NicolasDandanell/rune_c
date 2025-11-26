#include "rune_decode.h"

#include "release.rune.h"

void beforeEach_decode_submessage(void) {

}

void test_decode_simple_nested() {
    const size_t message_size = 15;
    const uint8_t test_message[15] = {
        RUNE_BUILD_HEADER(RUNE_CLEAR_FIELD, 0),

        RUNE_BUILD_HEADER(RUNE_ARRAY_SMALL, 1), 7,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0), 1,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 1), 2,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_SHORT, 3), 0, 1,

        RUNE_BUILD_HEADER(RUNE_PRIMITIVE_INT, 2),
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 0),  0xFF,
            RUNE_BUILD_HEADER(RUNE_PRIMITIVE_BYTE, 2),  0xFF
    };

    uint8_t compare_buffer[0x100] = { 0 };

    release_t resulting_release = RELEASE_INIT;

    memset(resulting_release.signature, 0xDD, 64);

    rune_status_t status = rune_decode(test_message, message_size, (uint8_t*)&resulting_release, RELEASE_DESCRIPTOR);

    assert(status == RUNE_SUCCESS);
    assert(memcmp(&resulting_release.signature, compare_buffer, 64) == 0);
    assert(resulting_release.version.major == 1);
    assert(resulting_release.version.minor == 2);
    assert(resulting_release.version.patch == 0);
    assert(resulting_release.version.pre_release.stage == 0x00);
    assert(resulting_release.version.pre_release.version == 0x01);
    assert(memcmp(resulting_release.git_sha.sha, compare_buffer, 20) == 0);
    assert(memcmp(resulting_release.git_sha.committer, compare_buffer, 0x100) == 0);
    assert(resulting_release.git_sha.dirty == false);
}
