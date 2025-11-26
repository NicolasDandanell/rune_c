#include "release.rune.h"

#include "rune.h"

const rune_descriptor_t* release_field_descriptors[2] = {
    &version_descriptor,
    &git_sha_descriptor
};

const rune_descriptor_t release_descriptor = {
    .descriptor_flags         = 0b110,
    .field_descriptors        = release_field_descriptors,
    .size                     = sizeof(release_t),
    .largest_field            = 2,
    .parsing_data             = {
        .has_verification     = true,
    },
    .field_info               = {
    /*  .signature: Verifier field - 0 */ {
            .offset = offsetof(release_t, signature),
            .size   = (sizeof(uint8_t) * 64),
        },
    /*  .version:   1 */ {
            .offset = offsetof(release_t, version),
            .size   = sizeof(version_t),
        },
    /*  .git_sha:   2 */ {
            .offset = offsetof(release_t, git_sha),
            .size   = sizeof(git_sha_t),
        } 
    }
};
