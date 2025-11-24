#include "version.rune.h"

#include "rune.h"

const rune_descriptor_t version_descriptor = {
    .descriptor_flags         = 0b0000,
    .field_descriptors        = NULL,
    .size                     = sizeof(version_t),
    .largest_field            = 3,
    .parsing_data             = {
        .has_verification     = false,
    },
    .field_info               = {
    /*  .major:       0 */ {
            .offset = offsetof(version_t, major),
            .size   = sizeof(uint8_t),
        },
    /*  .minor:       1 */ {
            .offset = offsetof(version_t, minor),
            .size   = sizeof(uint8_t),
        },
    /*  .patch:       2 */ {
            .offset = offsetof(version_t, patch),
            .size   = sizeof(uint8_t),
        },
    /*  .pre_release: 3 */ {
            .offset = offsetof(version_t, pre_release),
            .size   = sizeof(pre_release_t),
        } 
    }
};
