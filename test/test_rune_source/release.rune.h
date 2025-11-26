#ifndef RELEASE_RUNE_H
#define RELEASE_RUNE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdbool.h>
#include <stdint.h>

#include "rune.h"

#include "git_sha.rune.h"
#include "version.rune.h"

typedef struct release {
    uint8_t signature[64];
    version_t version;
    git_sha_t git_sha;
} release_t;

extern const rune_descriptor_t release_descriptor;

/** Initializes all values of the message, and subsequent sub-messages to 0 */
#define RELEASE_INIT (release_t) { \
    .signature = { 0 },            \
    .version   = VERSION_INIT,     \
    .git_sha   = GIT_SHA_INIT      \
}

/** Describes the message and all its fields, as is passed to encoding and decoding functions to indicate how to parse the message */
#define RELEASE_DESCRIPTOR &release_descriptor

/** Most efficient encoded size of this message while retaining all data bytes. Rune encoders should generally aim for this as the maximum encoded size */
#define RELEASE_OPTIMAL_ENCODED_SIZE 363

/** Most inefficient encoded size possible for this message. This should be used to allocate buffers when for the decoder if the encoder implementation is not known */
#define RELEASE_PESSIMAL_ENCODED_SIZE 396

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RELEASE_RUNE_H */
