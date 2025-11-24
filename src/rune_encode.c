#include "rune_encode.h"
#include "rune.h"
#include "rune_operations.h"

#ifdef RUNE_UNIT_TEST
#include <assert.h>
#include <stdio.h>
// Printing for unit testing
#define RUNE_TEST_PRINT(string, ...) printf(string, ##__VA_ARGS__)
// Test assertions
#define RUNE_ASSERT(assertion)       assert(assertion)
#else
// Printing for unit testing
#define RUNE_TEST_PRINT(string, ...)
// Test assertions
#define RUNE_ASSERT(assertion)
#endif

/* (RUNE_POPCOUNT(data_size) == 1) && ((data_size & 0xFFFFFFF0) == 0); */

// rune_status_t encode_message(const uint8_t* restrict struct_bytes, const size_t struct_size, uint8_t* restrict encoded_buffer, const size_t buffer_size, size_t* restrict encoded_size, const rune_descriptor_t* restrict descriptor) {
//     return 0;
// }

#define RUNE_BUILD_HEADER(packaging, index) ((packaging << 5) & RUNE_PACKAGING_BITS | (index & RUNE_FIELD_INDEX_BITS))

#define DATA_SIZE_BYTE_SIZE(data_size) (4 - (RUNE_CLZ(data_size, 32) / 8))

#define RUNE_BUILD_PACKAGING(metadata_size, data_size) (uint8_t)(((metadata_size != 0) << 2) | RUNE_CTZ((metadata_size * (metadata_size != 0)) | (data_size * (metadata_size == 0)), 0))

/** Finds how many non-zero bytes of data a field contains */
#define FIELD_DATA_CONTENT(field_bytes, field_size, data_size) \
    /* Optimize for 4 byte reading later */                    \
    for (uint_fast32_t i = field_size; i > 0; --i) {           \
        if (field_bytes[i - 1] != 0) {                         \
            data_size = i;                                     \
            break;                                             \
        }                                                      \
    }

// 0xC0
uint32_t rune_encoded_size(const uint8_t* restrict struct_bytes, const rune_descriptor_t* restrict descriptor) {
    RUNE_ASSERT(struct_bytes != NULL);
    RUNE_ASSERT(descriptor != NULL);

    int_fast8_t index = 0;
    uint_fast32_t encoded_size = 0;

    do {
        // Get descriptor & field pointer for easier readability
        const rune_field_info_t* restrict field_descriptor = &descriptor->field_info[index];
        const uint8_t* restrict field_bytes = &struct_bytes[field_descriptor->offset];

        uint_fast32_t data_size = 0;

        // Submessage fields will never have the size of 0
        if (FIELD_IS_SUBMESSAGE(descriptor, index)) {
            const rune_descriptor_t* restrict submessage_descriptor = descriptor->field_descriptors[DESCRIPTOR_INDEX(descriptor, index)];

            data_size = rune_encoded_size(field_bytes, submessage_descriptor);
        } else {
            FIELD_DATA_CONTENT(field_bytes, field_descriptor->size, data_size);
        }

        // Increase index here since it will no longer be needed
        ++index;

        // Add header size
        encoded_size += data_size != 0;

        switch (data_size) {
            case 0: continue;
            case 1: {
                // Check for boolean case, otherwise fall through
                if (field_bytes[0] == 1) {
                    continue;
                }
            };

            case 2:
            case 4:
            case 8:
                break;

            default:
                encoded_size += DATA_SIZE_BYTE_SIZE(data_size);
                break;
        }

        encoded_size += data_size;
    } while (index <= descriptor->largest_field);

    return encoded_size;
}

rune_status_t rune_encode(const uint8_t* restrict struct_bytes, uint8_t* restrict encoded_buffer, const size_t encoded_buffer_size, size_t* restrict encoded_size, const rune_descriptor_t* descriptor) {
    RUNE_ASSERT(struct_bytes != NULL);
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(encoded_size != NULL);
    RUNE_ASSERT(descriptor != NULL);

    int_fast8_t index = 0;
    // uint_fast32_t encoded_size = 0;

    do {
        // Get descriptor & field pointer for easier readability
        const rune_field_info_t* restrict field_descriptor = &descriptor->field_info[index];
        const uint8_t* restrict field_bytes = &struct_bytes[field_descriptor->offset];

        uint32_t data_size = 0;

        if (FIELD_IS_SUBMESSAGE(descriptor, index)) {
            const rune_descriptor_t* restrict submessage_descriptor = descriptor->field_descriptors[DESCRIPTOR_INDEX(descriptor, index)];

            data_size = rune_encoded_size(field_bytes, submessage_descriptor);
        } else {
            FIELD_DATA_CONTENT(field_bytes, field_descriptor->size, data_size);
        }

        uint32_t metadata_size = 0;
        bool boolean_case = (data_size == 1) && (field_bytes[0] == 1);

        if (data_size != 0) {
            switch (data_size) {
                case 1:
                case 2:
                case 4:
                case 8:
                    break;

                default:
                    metadata_size = DATA_SIZE_BYTE_SIZE(data_size);
                    break;
            }

            // Add to encoded size, and use it for buffer bounds check
            *encoded_size += (1 + metadata_size + data_size - boolean_case);

            // Buffer bounds check
            if (*encoded_size > encoded_buffer_size) {
                return RUNE_OUT_OF_MESSAGE_BOUNDS;
            }

            // Check for boolean case
            if (!boolean_case) {
                const uint8_t packaging = RUNE_BUILD_PACKAGING(metadata_size, data_size);

                *encoded_buffer = RUNE_BUILD_HEADER(packaging, index);
                ++encoded_buffer;

                // Add size metadata if any
                for (uint8_t i = 0; i < metadata_size; ++i) {
                    *encoded_buffer = ((uint8_t*)&data_size)[i];
                    ++encoded_buffer;
                }

                // Add data
                for (uint32_t i = 0; i < data_size; ++i) {
                    *encoded_buffer = field_bytes[i];
                    ++encoded_buffer;
                }
            } else {
                // Boolean case
                *encoded_buffer = RUNE_BUILD_HEADER(0b111, index);
                ++encoded_buffer;
            }

        }

        ++index;

    } while (index <= descriptor->largest_field);

    return RUNE_SUCCESS;
}
