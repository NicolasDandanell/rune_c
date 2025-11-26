#include "rune_encode.h"

/** Finds how many non-zero bytes of data a field contains */
#define FIELD_DATA_CONTENT(field_bytes, field_size, data_size) \
    /* Optimize for 4 byte reading later */                    \
    for (uint_fast32_t i = field_size; i > 0; --i) {           \
        if (field_bytes[i - 1] != 0) {                         \
            data_size = i;                                     \
            break;                                             \
        }                                                      \
    }

size_t rune_encoded_size(const uint8_t* restrict struct_bytes, const rune_descriptor_t* restrict descriptor, const bool encode_clearance) {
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

            data_size = rune_encoded_size(field_bytes, submessage_descriptor, encode_clearance);
        } else {
            FIELD_DATA_CONTENT(field_bytes, field_descriptor->size, data_size);
        }

        // Increase index here since it will no longer be needed
        ++index;

        // Add header size
        encoded_size += data_size != 0;

        switch (data_size) {
            case 0:
                encoded_size += encode_clearance;
                continue;

            case 1:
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

rune_status_t rune_encode(const uint8_t* restrict struct_bytes, uint8_t* restrict encoded_buffer, const size_t encoded_buffer_size, size_t* restrict encoded_size, const rune_descriptor_t* descriptor, const bool encode_clearance) {
    RUNE_ASSERT(struct_bytes != NULL);
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(encoded_size != NULL);
    RUNE_ASSERT(descriptor != NULL);

    int_fast8_t index = 0;

    do {
        // Get descriptor & field pointer for easier readability
        const rune_field_info_t* restrict field_descriptor = &descriptor->field_info[index];
        const uint8_t* restrict field_bytes = &struct_bytes[field_descriptor->offset];

        uint32_t data_size = 0;

        if (FIELD_IS_SUBMESSAGE(descriptor, index)) {
            const rune_descriptor_t* restrict submessage_descriptor = descriptor->field_descriptors[DESCRIPTOR_INDEX(descriptor, index)];

            data_size = rune_encoded_size(field_bytes, submessage_descriptor, encode_clearance);
        } else {
            FIELD_DATA_CONTENT(field_bytes, field_descriptor->size, data_size);
        }

        uint32_t metadata_size = 0;

        // Check if data is zero, and whether to encode zero valued data to clear field
        if (data_size != 0 || encode_clearance) {
            switch (data_size) {
                case 0:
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
            const size_t total_field_size = (1 + metadata_size + data_size);
            *encoded_size += total_field_size;

            // Buffer bounds check
            if (*encoded_size > encoded_buffer_size) {
                return RUNE_OUT_OF_MESSAGE_BOUNDS;
            }

            const uint8_t packaging = data_size != 0 ? RUNE_BUILD_PACKAGING(metadata_size, data_size) : RUNE_CLEAR_FIELD;

            *encoded_buffer = RUNE_BUILD_HEADER(packaging, index);
            ++encoded_buffer;

            // Add size metadata if any
            for (uint8_t i = 0; i < metadata_size; ++i) {
                *encoded_buffer = ((uint8_t*)&data_size)[i];
                ++encoded_buffer;
            }

            if (FIELD_IS_SUBMESSAGE(descriptor, index) && data_size != 0) {
                // Get descriptor of submessage
                const rune_descriptor_t* restrict submessage_descriptor = descriptor->field_descriptors[DESCRIPTOR_INDEX(descriptor, index)];

                size_t space_available = encoded_buffer_size - *encoded_size - total_field_size;
                size_t submessage_encoded_size = 0;

                // Decode submessage recursively
                rune_status_t status = rune_encode(field_bytes, encoded_buffer, space_available, &submessage_encoded_size, submessage_descriptor, encode_clearance);

                encoded_buffer += submessage_encoded_size;

                if (status != RUNE_SUCCESS) {
                    return status;
                }
            } else {
                // Add data
                for (uint32_t i = 0; i < data_size; ++i) {
                    *encoded_buffer = field_bytes[i];
                    ++encoded_buffer;
                }
            }
        }

        ++index;

    } while (index <= descriptor->largest_field);

    return RUNE_SUCCESS;
}
