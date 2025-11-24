#ifndef VERSION_RUNE_H
#define VERSION_RUNE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdbool.h>
#include <stdint.h>

#include "rune.h"

typedef enum version_match: uint8_t {
    /** Default version match. Versions that are either the same or higher will be accepted as valid */
    SAME_OR_HIGHER = 0,

    /** Accept only installed images of this exact version. Higher version will be downgraded */
    EXACT_VERSION  = 1,

    /** Force the update through, regardless of what image is currently installed */
    FORCE_VERSION  = 2
} version_match_t;

#define VERSION_MATCH_INIT SAME_OR_HIGHER

typedef enum pre_release_stage: char {
    NO_PRERELEASE     = 0x00,
    ALPHA             = 0x61,
    BETA              = 0x62,
    RELEASE_CANDIDATE = 0x63,
    DEVELOPMENT       = 0x64
} pre_release_stage_t;

#define PRE_RELEASE_STAGE_INIT NO_PRERELEASE

/** Prerelease - Consists of two bytes, with the first marking the prerelease stage, and the second the prerelease version
    Supported stages are: 'a' for Alpha, 'b' for beta, 'c' for release-candidate, and 'd' for development. Development versions are not compared, and are all assumed to be different.
    Supported prerelease versions range from 0-255.
    E.g. ['a', 0x05] would indicate Alpha v5, and ['c', 0x0D] would indicate release candidate v13 */
typedef struct __attribute__((packed)) pre_release {
    /** A type of prerelease from the PreReleaseStage enum */
    pre_release_stage_t stage;

    /** Simple prerelease version number from 0 - 255. More than 255 attempts at a release would be troubling... */
    uint8_t version;
} pre_release_t;

/** Initializes all values of the message, and subsequent sub-messages to 0 */
#define PRE_RELEASE_INIT (pre_release_t) { \
    .stage   = PRE_RELEASE_STAGE_INIT,     \
    .version = 0                           \
}

typedef struct version {
    /** Prerelease version (if any) */
    pre_release_t pre_release;

    /** Major version */
    uint8_t major;

    /** Minor version  */
    uint8_t minor;

    /** Patch version  */
    uint8_t patch;
} version_t;

extern const rune_descriptor_t version_descriptor;

/** Initializes all values of the message, and subsequent sub-messages to 0 */
#define VERSION_INIT (version_t) {   \
    .pre_release = PRE_RELEASE_INIT, \
    .major       = 0,                \
    .minor       = 0,                \
    .patch       = 0                 \
}

/** Describes the message and all its fields, as is passed to encoding and decoding functions to indicate how to parse the message */
#define VERSION_DESCRIPTOR &version_descriptor

/** Most efficient encoded size of this message while retaining all data bytes. Rune encoders should generally aim for this as the maximum encoded size */
#define VERSION_OPTIMAL_ENCODED_SIZE 9

/** Most inefficient encoded size possible for this message. This should be used to allocate buffers when for the decoder if the encoder implementation is not known */
#define VERSION_PESSIMAL_ENCODED_SIZE 25

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* VERSION_RUNE_H */
