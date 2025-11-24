#ifndef GIT_SHA_RUNE_H
#define GIT_SHA_RUNE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdbool.h>
#include <stdint.h>

#include "rune.h"

typedef struct git_sha {
    /** Full Git Sha of 20 bytes */
    uint8_t sha[20];

    /** Name of the person who created the commit. Large for testing purposes  */
    char committer[0x100];

    /** Whether the code has has been modified from the commit */
    bool dirty;
} git_sha_t;

extern const rune_descriptor_t git_sha_descriptor;

/** Initializes all values of the message, and subsequent sub-messages to 0 */
#define GIT_SHA_INIT (git_sha_t) { \
    .sha       = { 0 },            \
    .committer = { 0 },            \
    .dirty     = false             \
}

/** Describes the message and all its fields, as is passed to encoding and decoding functions to indicate how to parse the message */
#define GIT_SHA_DESCRIPTOR &git_sha_descriptor

/** Most efficient encoded size of this message while retaining all data bytes. Rune encoders should generally aim for this as the maximum encoded size */
#define GIT_SHA_OPTIMAL_ENCODED_SIZE 283

/** Most inefficient encoded size possible for this message. This should be used to allocate buffers when for the decoder if the encoder implementation is not known */
#define GIT_SHA_PESSIMAL_ENCODED_SIZE 292

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* GIT_SHA_RUNE_H */
