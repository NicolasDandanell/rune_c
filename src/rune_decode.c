#include <stdbool.h>
// #include <string.h>
#include "string.h"

#include "rune_decode.h"

// Add as optional flag
#define assert(X)

/**
 * @brief Enum for decoding style. Will define how the resulting struct is populated.
 */
typedef enum field_clearance {
    /** Clear all the struct fields that are present in the encoded message */
    CLEAR_PRESENT = 0,
    /** Clear all the struct fields */
    CLEAR_ALL     = 1,
    /** Do not clear any of the struct fields (Assumes pristine zero-initialized struct) */
    CLEAR_NONE    = 2
} field_clearance_t;

#define CLEAR_FIELD(clearance, field, field_size) \
    if (clearance == CLEAR_PRESENT) {             \
        memset(field, 0x00, field_size);          \
    }                                             \

#define CLEAR_ALL_FIELDS(clearance, resulting_struct, struct_size) \
    if (clearance == CLEAR_ALL) {                                  \
        memset(resulting_struct, 0x00, struct_size);               \
    }

// Declare external definition of the parser array (generated on compilation of .rune files)
extern message_info_t* parser_array[RUNE_PARSER_COUNT];

/** Get the parser struct of a given message type from its index */
inline message_info_t* get_parser(RUNE_PARSER_INDEX_TYPE parser_index) {
    return parser_array[parser_index - 1];
}

// 0xE4 -> 0x110 - 0x144
static size_t decode_message(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser, field_clearance_t clearance) {

    // Assert that none of the pointers are NULL
    assert(message_bytes != NULL);
    assert(resulting_message != NULL);
    assert(message_parser != NULL);

    // Clear all fields if clearance set to CLEAR_ALL
    CLEAR_ALL_FIELDS(clearance, resulting_message, message_parser->message_size);

    // Expected end address of the message buffer
    int8_t previous_field_index = -1;
    const size_t expected_end = (size_t)message_bytes + message_size;
    size_t error = 0;

    bool has_verification_field = message_parser->verification_index >= 0;

    do {
        // Parse field header
        // ———————————————————

        uint32_t data_size = 0;

        field_header_t header = (field_header_t) {
            // 3 most significant bits contain packaging type
            .packaging = (*message_bytes >> 5) & 0b111,
            // 5 least signification bits contain field index
            .index    = *message_bytes & RUNE_FIELD_INDEX_BITS
        };

        bool is_verification_field = has_verification_field && (header.index == RUNE_VERIFICATION_FIELD);

        if (is_verification_field) {
            // If the field is the verification field, set it to the index after the largest known message index, as that will be its position in the field_info array of the message parser
            header.index = message_parser->verification_index;
        }

        // See if the field is inside the known range (taking into the account that the message parser will have the value of largest_field + 1)
        if (header.index > (message_parser->largest_field - is_verification_field)) {
            // If the message has a field outside the known range, then stop parsing there, as messages need to be parsed in numerical order, and from here on we can't parse the message
            break;
        }

        // PREVIOUS
        // —————————
        //
        // Check if field is within the known range (And not the verification field)
        // if (header.index != VERIFICATION_FIELD) {
        //     if (header.index > message_parser->largest_field) {
        //         // If the message has a field outside the known range, then stop parsing there, as messages need to be parsed in numerical order, and from here on we can't parse the message
        //         break;
        //     }
        // } else {
        //     header.index = message_parser->verification_index;
        // }

        // Check for sudden NULL, which if not the first byte of the message, indicates an end of message.
        // · OTHERWISE - have an index which is the field number, and add it as we parse. If the next field is equal or smaller, consider it an end of message.
        // · Alternatively, if the message field was a VERIFICATION_FIELD, yet this message does not have a verification field declared in the parser, the "message_parser->verification_index"
        //   would be -128, making this next check fail
        if (previous_field_index >= header.index) {
            break;
        }

        previous_field_index = header.index;

        // Above check ensures this array access wil be valid
        const field_info_t* field_info = &message_parser->field_info[header.index];

        ++message_bytes;

        // Special case - Boolean
        // ———————————————————————

        if (header.packaging != BOOLEAN_TRUE) {

            // Main cases
            // ———————————

            const uint8_t type_size = (header.packaging & 0x03);
            uint8_t metadata_size = 0;

            // Primitive case
            // ———————————————

            data_size = (1 << type_size);

            // Array or submessage
            // ————————————————————

            // Metadata will be set to 0 if not an array, making the next operations inconsequential
            metadata_size = (1 << type_size) * ((header.packaging & ARRAY_SMALL) != 0);

            // Safety check - Within message bounds
            if (((size_t)message_bytes + metadata_size) > expected_end) {
                error = OUT_OF_MESSAGE_BOUNDS;
                return error;
            }

            // Get size of data (if no error)
            memcpy(&data_size, message_bytes, (metadata_size * (error == 0)));

            // Increment counter. If there was an error, operation will be aborted, so it does not matter in that case
            message_bytes += metadata_size;

            // Last safety checks
            // ———————————————————

            // Safety check - Within message bounds
            if (((size_t)message_bytes + data_size) > expected_end) {
                error = OUT_OF_MESSAGE_BOUNDS;
                return error;
            }

            // Check if field is known - Skipped field indexes will have a size of 0
            if (field_info->size != 0) {

                // Safety check - Within field bounds
                if (data_size > field_info->size) {
                    error = OUT_OF_FIELD_BOUNDS;
                    return error;
                }

                // Copy the data
                // ——————————————

                if (field_info->parser_index == RUNE_NO_PARSER) {

                    //Primitives
                    // ——————————

                    // Clear field if clearance is CLEAR_PRESENT
                    CLEAR_FIELD(clearance, &resulting_message[field_info->offset], field_info->size)

                    // Copy the data into the field space
                    memcpy(&resulting_message[field_info->offset], message_bytes, data_size);
                } else {

                    // Submessages
                    // ————————————

                    error = decode_message(message_bytes, data_size, &resulting_message[field_info->offset], get_parser(field_info->parser_index), clearance);

                    if (error != NO_ERROR) {
                        return error;
                    }
                }
            }

            message_bytes += data_size;
        } else {
            // Check if field is known - Skipped field indexes will have a size of 0
            if (field_info->size != 0) {
                resulting_message[field_info->offset] = true;
            }
        }
    } while ((size_t)message_bytes < expected_end);

    return NO_ERROR;
}

/**
 * @brief Decode a message assuming all the fields are zero-initialized
 *
 * @param message_bytes
 * @param message_size
 * @param resulting_message
 * @param message_parser
 * @return size_t
 */
size_t decode_message_pristine(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser) {

    // Assume the message is already 0, and populate the fields which are present
    return decode_message(message_bytes, message_size, resulting_message, message_parser, CLEAR_NONE);
}

/** Decodes the message overwriting all fields, and assuming all missing fields are 0. */
size_t decode_message_absolute(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser) {

    // Clear all fields (even those not present), then add the values
    // Non-present fields will thus set to 0
    return decode_message(message_bytes, message_size, resulting_message, message_parser, CLEAR_ALL);
}

/** Decodes the message, changing only the sent fields and keeping all others as is. */
size_t decode_message_delta(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser) {

    // Clear field if present, and add value
    // Non-present fields will thus be left as is
    return decode_message(message_bytes, message_size, resulting_message, message_parser, CLEAR_PRESENT);

}

// get_verification_position - 0x5C
size_t get_verification_position(const uint8_t* message_bytes, const size_t message_size, size_t* verification_position) {
    // Assert that none of the pointers are NULL
    assert(message_bytes != NULL);
    assert(verification_position != NULL);

    const size_t expected_end = (size_t)message_bytes + message_size;
    int8_t field_index = -1;
    size_t error = NO_VERIFICATION_FIELD;

    *verification_position = 0;

    do {
        uint32_t data_size = 0;

        const field_header_t header = (field_header_t) {
            .packaging = (*message_bytes >> 5) & 0b111,
            .index    = *message_bytes & RUNE_FIELD_INDEX_BITS
        };

        if ((header.index == RUNE_VERIFICATION_FIELD)) {
            *verification_position = (expected_end - (size_t)message_bytes);
            error = NO_ERROR;
            return error;
        }

        // Check for sudden NULL, which if not the first byte of the message, indicates an end of message.
        // OTHERWISE - have an index which is the field index, and add it as we parse. If the next field is smaller, consider it an end of message.
        if (field_index >= header.index) {
            break;
        }

        field_index = header.index;

        ++message_bytes;

        if (header.packaging != BOOLEAN_TRUE) {
            uint8_t type_size = (header.packaging & 0x03);
            uint8_t metadata_size = 0;

            // Primitive case
            // ———————————————

            data_size = (1 << type_size);

            // Array or submessage
            // ————————————————————

            // Metadata will be set to 0 if not an array, making the next operations inconsequential
            metadata_size = (1 << type_size) * ((header.packaging & ARRAY_SMALL) != 0);

            // Safety check - Within message bounds
            if (((size_t)message_bytes + metadata_size) > expected_end) {
                error = OUT_OF_MESSAGE_BOUNDS;
                return error;
            }

            // Get size of data (if no error)
            if ((metadata_size * (error == 0)) != 0) {
                memcpy(&data_size, message_bytes, metadata_size);
            }

            // Increment counter. If there was an error, operation will be aborted, so it does not matter in that case
            message_bytes += metadata_size;

            // Safety check - Within message bounds
            if (((size_t)message_bytes + data_size) > expected_end) {
                error = OUT_OF_MESSAGE_BOUNDS;
                return error;
            }

            message_bytes += data_size;
        }
    } while ((size_t)message_bytes < expected_end);

    return error;
}

size_t dummy_function(size_t index) {
    return index;
}
