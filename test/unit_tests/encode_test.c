#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <assert.h>

#include "version.rune.h"

#include "rune_encode.h"

void beforeEach_encode(void) {

}


void test_get_encoded_size_0(void) {
    version_t version = VERSION_INIT;

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(0 == encoded_size);
}

void test_get_encoded_size_1(void) {
    version_t version = {
        .major = 0,
        .minor = 0,
        .patch = 0,
        .pre_release = { 1, 0 }
    };

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(1 == encoded_size);
}

void test_get_encoded_size_3(void) {
    version_t version = {
        .major = 1,
        .minor = 1,
        .patch = 1,
        .pre_release = { 0, 0 }
    };

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(3 == encoded_size);
}

void test_get_encoded_size_5(void) {
    version_t version = {
        .major = 1,             // 1 (Header) + 1            = 2
        .minor = 1,             // 1 (Header)                = 1
        .patch = 3,             // 1 (Header) + 1            = 2
        .pre_release = { 1, 0 } // 1 (Header) + 1 (Size) + 1 = 3
    };

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(5 == encoded_size);
}

void test_get_encoded_size_6(void) {
    version_t version = {
        .major = 2,
        .minor = 5,
        .patch = 3,
        .pre_release = { 0, 0 }
    };

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(6 == encoded_size);
}

void test_get_encoded_size_8(void) {
    version_t version = {
        .major = 2,             // 1 (Header) + 1            = 2
        .minor = 1,             // 1 (Header)                = 1
        .patch = 3,             // 1 (Header) + 1            = 2
        .pre_release = { 0, 1 } // 1 (Header) + 1 (Size) + 2 = 4
    };

    size_t encoded_size = get_encoded_size((uint8_t*)&version, sizeof(version_t), VERSION_DESCRIPTOR);

    assert(8 == encoded_size);
}
