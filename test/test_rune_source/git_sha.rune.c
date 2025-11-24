#include "git_sha.rune.h"

#include "rune.h"

const rune_descriptor_t git_sha_descriptor = {
    .descriptor_flags         = 0b000,
    .field_descriptors        = NULL,
    .size                     = sizeof(git_sha_t),
    .largest_field            = 2,
    .parsing_data             = {
        .has_verification     = false,
    },
    .field_info               = {
    /*  .sha:       0 */ {
            .offset = offsetof(git_sha_t, sha),
            .size   = (sizeof(uint8_t) * 20),
        },
    /*  .committer: 1 */ {
            .offset = offsetof(git_sha_t, committer),
            .size   = (sizeof(char) * 0x100),
        },
    /*  .dirty:     2 */ {
            .offset = offsetof(git_sha_t, dirty),
            .size   = sizeof(bool),
        } 
    }
};
