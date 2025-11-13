#include "rune.h"
#include "rune_decode.h"
#include <string.h>

// Add as optional flag
#define RUNE_ASSERT(X)

// Clear memory area, setting it all to 0x00. Used instead of memset(0x00) for speed, and in case no std library is required
// Note: Unknown fields will not clear anything, as their size is zero, so data_start == data_end
#define RUNE_CLEAR_MEMORY(data_start, data_end) {          \
    uint8_t* restrict clearing_pointer = data_start;       \
    if (data_start < data_end) {                           \
        do {                                               \
            if (data_end - clearing_pointer >= 4) {        \
                *(uint32_t*)clearing_pointer = 0x00000000; \
                clearing_pointer += 4;                     \
            } else {                                       \
                *clearing_pointer = 0x00;                  \
                clearing_pointer += 1;                     \
            }                                              \
        } while (clearing_pointer < data_end);             \
    }                                                      \
}

static rune_status_t rune_decode_internal(const uint8_t* restrict encoded_buffer, const size_t buffer_size, uint8_t* restrict resulting_message, const rune_descriptor_t* restrict descriptor, bool clear_fields) {
    const uintptr_t expected_end = (uintptr_t)encoded_buffer + buffer_size;

    int_fast8_t previous_index = -1;

    do {
        // Parse field header
        // ———————————————————

        const rune_packaging_t packaging = (*encoded_buffer & RUNE_PACKAGING_BITS) >> 5;
        const int_fast8_t index = *encoded_buffer & RUNE_FIELD_INDEX_BITS;
        uint32_t size = ((uint32_t)1 << (packaging & 0b011));

        // Check that we are parsing fields in order. Fields must be encoded in ascending index order
        if (previous_index >= index) {
            return RUNE_MALFORMED_MESSAGE;
        }

        // See if the field is inside the known range. If not stop parsing
        if (index > descriptor->largest_field) {
            break;
        }

        // Update previous index for next loop iteration
        previous_index = index;

        const rune_field_info_t* restrict field_info = &descriptor->field_info[index];

        const bool known_field = field_info->size != 0;

        // Advance pointer. Will hit either data, next header if boolean, or end of message
        ++encoded_buffer;

        if (packaging == RUNE_BOOLEAN_TRUE) {
            // Check if field is known
            if (known_field) {
                // Clear field if flag is set
                if (clear_fields) {
                    const uint8_t* end_of_field = &resulting_message[field_info->offset + field_info->size];
                    uint8_t* restrict field_pointer = &resulting_message[field_info->offset];
                    RUNE_CLEAR_MEMORY(field_pointer, end_of_field);
                }

                // Set field value to 1
                resulting_message[field_info->offset] = true;
            }
        } else {
            // Check if the data is within the message bounds
            if ((uintptr_t)encoded_buffer + size > expected_end) {
                return RUNE_OUT_OF_MESSAGE_BOUNDS;
            }

            // Array case
            // ———————————

            uint8_t* size_ptr = (uint8_t*)&size;

            // Check to see if data type is array. Boolean cases will have already been sorted out
            bool is_array = (packaging & RUNE_ARRAY_SMALL) != 0;

            // Will be 0 if data type not array
            const uint_fast32_t array_size_counter = size * is_array;

            // Will only run if array_size_counter is not 0, which would be the case if the data type is a primitive
            for (uint_fast32_t i = 0; i < array_size_counter; ++i) {
                *size_ptr = *encoded_buffer;
                ++size_ptr;
                ++encoded_buffer;
            }

            // Check that the data is within the bounds of the message (there will be a new size and new encoded_buffer position if data type is array)
            if ((uintptr_t)encoded_buffer + size > expected_end) {
                return RUNE_OUT_OF_MESSAGE_BOUNDS;
            }

            // Add data to resulting message
            // ——————————————————————————————

            // Check if message fits within field bounds
            if (known_field * (size > field_info->size)) {
                return RUNE_OUT_OF_FIELD_BOUNDS;
            }

            bool is_submessage = FIELD_IS_SUBMESSAGE(descriptor, index);

            // Bear in mind, unknown fields will never be submessages
            if (is_submessage) {
                // Get descriptor of submessage
                const rune_descriptor_t* restrict submessage_descriptor = descriptor->field_descriptors[DESCRIPTOR_INDEX(descriptor, index)];

                // Parse submessage recursively
                const rune_status_t status = rune_decode_internal(encoded_buffer, size, &resulting_message[field_info->offset], submessage_descriptor, clear_fields);

                if (status != RUNE_SUCCESS) {
                    return status;
                }

            } else {
                const uint8_t* field_endpoint = &resulting_message[field_info->offset + size];
                const uint8_t* end_of_field = &resulting_message[field_info->offset + field_info->size];
                uint8_t* restrict field_pointer = &resulting_message[field_info->offset];

                // Clear fields if flag is set
                if (clear_fields) {
                    // If field is unknown, then starting point will be the same as the end point
                    RUNE_CLEAR_MEMORY(field_pointer, end_of_field);
                }

                do {
                    if (field_endpoint - field_pointer >= 4) {
                        // Set only value if field is known
                        if (known_field) {
                            *(uint32_t*)field_pointer = *(uint32_t*)encoded_buffer;
                        }
                        field_pointer += 4;
                        encoded_buffer += 4;
                    } else {
                        // Set only value if field is known
                        if (known_field) {
                            *field_pointer = *encoded_buffer;
                        }
                        field_pointer += 1;
                        encoded_buffer += 1;
                    }
                } while (field_pointer < field_endpoint);
            }
        }

        // Check that we have not reached or surpassed the end of the message
        // Also, check for null termination, and break without error if a null terminator is found
        // Previous index is not needed, as at this point it was set to whatever was just parsed, and thus the next index cannot legally be 0 ever
    } while (((uintptr_t)encoded_buffer < expected_end) && (*encoded_buffer != 0x00));

    return RUNE_SUCCESS;
}

rune_status_t rune_decode_absolute(const uint8_t* restrict encoded_buffer, const size_t buffer_size, uint8_t* restrict resulting_message, const rune_descriptor_t* restrict descriptor) {
    // Assert that none of the pointers are NULL
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(resulting_message != NULL);
    RUNE_ASSERT(descriptor != NULL);

    // Clear resulting message
    RUNE_CLEAR_MEMORY(resulting_message, &resulting_message[descriptor->size]);

    // Decode encoded message
    return rune_decode_internal(encoded_buffer, buffer_size, resulting_message, descriptor, false);
}

rune_status_t rune_decode_delta(const uint8_t* restrict encoded_buffer, const size_t buffer_size, uint8_t* restrict resulting_message, const rune_descriptor_t* restrict descriptor) {
    // Assert that none of the pointers are NULL
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(resulting_message != NULL);
    RUNE_ASSERT(descriptor != NULL);

    // Decode encoded message
    return rune_decode_internal(encoded_buffer, buffer_size, resulting_message, descriptor, true);
}

rune_status_t rune_decode_pristine(const uint8_t* restrict encoded_buffer, const size_t buffer_size, uint8_t* restrict resulting_message, const rune_descriptor_t* restrict descriptor) {
    // Assert that none of the pointers are NULL
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(resulting_message != NULL);
    RUNE_ASSERT(descriptor != NULL);

    // Decode encoded message
    return rune_decode_internal(encoded_buffer, buffer_size, resulting_message, descriptor, false);
}

rune_status_t rune_extract_verifier(const uint8_t* restrict encoded_buffer, const size_t buffer_size, uint8_t* restrict verifier, size_t* data_start_index, const rune_descriptor_t* restrict descriptor) {
    // Assert that none of the pointers are NULL
    RUNE_ASSERT(encoded_buffer != NULL);
    RUNE_ASSERT(verifier != NULL);
    RUNE_ASSERT(data_start_index != NULL);
    RUNE_ASSERT(descriptor != NULL);

    // Check if field had a declared verifier
    if (!descriptor->parsing_data.has_verification) {
        return RUNE_NO_VERIFIER;
    }

    const uintptr_t data_start = (uintptr_t)encoded_buffer;
    const uintptr_t expected_end = (uintptr_t)encoded_buffer + buffer_size;

    const rune_packaging_t packaging = (*encoded_buffer & RUNE_PACKAGING_BITS) >> 5;
    const int_fast8_t index = *encoded_buffer & RUNE_FIELD_INDEX_BITS;
    uint32_t size = (1 << (packaging & 0b011));

    const rune_field_info_t* verifier_field = &descriptor->field_info[0];

    // Verifier fields have index 0. Since fields must be encoded in order, if the first field is not 0, then there is no verifier in message.
    if (index != 0) {
        return RUNE_NO_VERIFIER;
    }

    // Get data size if array type
    // ————————————————————————————

    // Out of message bounds check
    if ((uintptr_t)encoded_buffer + size > expected_end) {
        return RUNE_OUT_OF_MESSAGE_BOUNDS;
    }

    uint8_t* size_ptr = (uint8_t*)&size;
    const uint_fast32_t array_size_counter = size * ((packaging & RUNE_ARRAY_SMALL) >> 2);

    // Will only run if array_size_counter is not 0, which would indicate
    for (uint_fast32_t i = 0; i < array_size_counter; ++i) {
        *size_ptr = *encoded_buffer;
        ++size_ptr;
        ++encoded_buffer;
    }

    // Size check
    // ———————————

    // Out of message bounds check
    if ((uintptr_t)encoded_buffer + size > expected_end) {
        return RUNE_OUT_OF_MESSAGE_BOUNDS;
    }

    // Out of field bounds check
    if (size > verifier_field->size) {
        return RUNE_OUT_OF_FIELD_BOUNDS;
    }

    // Extract data into provided pointer
    // ———————————————————————————————————

    const uint8_t* field_endpoint = &verifier[verifier_field->offset + size];
    const uint8_t* end_of_field = &verifier[verifier_field->offset + verifier_field->size];
    uint8_t* restrict field_pointer = &verifier[verifier_field->offset];

    do {
        if (field_endpoint - field_pointer >= 4) {
            // Set only value if field is known
            *(uint32_t*)field_pointer = *(uint32_t*)encoded_buffer;
            field_pointer += 4;
            encoded_buffer += 4;
        } else {
            // Set only value if field is known
            *field_pointer = *encoded_buffer;
            field_pointer += 1;
            encoded_buffer += 1;
        }
    } while (field_pointer < field_endpoint);

    // Return size through pointer
    *data_start_index = (uintptr_t)encoded_buffer - data_start;

    return RUNE_SUCCESS;
}
