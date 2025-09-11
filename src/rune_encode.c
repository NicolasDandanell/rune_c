#define ENCODING

// #include <string.h>

// Add ifdef check for local / own implementation???
#include "string.h"

#include "rune_encode.h"

#ifdef UNIT_TEST
#include <assert.h>
#include <stdio.h>
// Printing for unit testing
#define TEST_PRINT(string, ...) printf(string, ##__VA_ARGS__)
// Test assertions
#define ASSERT(assertion)       assert(assertion)
#else
// Printing for unit testing
#define TEST_PRINT(string, ...)
// Test assertions
#define ASSERT(assertion)
#endif

#ifdef __builtin_clzg
// Count Leading Zero bits in 32 bit number
#define CLZ(value, fallback) __builtin_clzg(value, fallback)
#else
// Count Leading Zero bits in 32 bit number
#define CLZ(value, fallback) __builtin_clz(value)
#endif


/*

32 bit architecture implementation

    --> Parser array index tells us if submessage

    <= 4 bytes --> Cast to u32 and send size compressed

    == 8 -> send as u64

    All else as array

*/

// ————————————————————————————————————————————————————————
// ————————————————————————————————————————————————————————
// ————————————————————————————————————————————————————————

// Actually... The below has a problem due to the need to run size recursion first is only a problem for substructs.
// Thus, we cannot call a function recursively that will add to the buffer, since it will not know the exact index at which to add it to...

// Calculate Sizes AND ADD THEM TO BUFFER ALONG WITH HEADERS !!!
// Then after, populate buffer based on sizes in the buffer

// NO NEED FOR BELOW, AS HEADERS WILL BE ADDED
// Add uin32_t as bitmap of whether a field was skipped because of being 0 or not

// Problem with sizes

// REMEMBER !!!
// The need to run size recursion first is only a problem for substructs...


// ————————————————————————————————————————————————————————
// ————————————————————————————————————————————————————————
// ————————————————————————————————————————————————————————



#define HEADER_SIZE 1

// This is possible, because a struct size of > UINT32_MAX is not supported
#define CALCULATE_BYTE_SIZE(value) ( \
    (value != 0) +                   \
    ((value & 0xFFFFFF00) != 0) +    \
    ((value & 0xFFFF0000) != 0) +    \
    ((value & 0xFF000000) != 0)      \
)

// !!!



// Index 0 - 0b000   1        + 1
// Index 1 - 0b001   2   / 1  0b001
// Index 2 - 0b010   4   / 2  0b010
// Index 3 - 0b011   4   / 2  0b010
// Index 4 - 0b100   8   / 4  0b100
// Index 5 - 0b101   8   / 4  0b100
// Index 6 - 0b110   8   / 4  0b100
// Index 7 - 0b111   8   / 4  0b100

// How to figure if the above can result in the desired values, as well as checking the last byte as well

// Size 1 - / 1
// Size 2 - / 2
// Size 3 - / 3
// Size 4 - / 3
// Size 5 - / 5
// Size 6 - / 5
// Size 7 - / 5
// Size 8 - / 5

// LSB - 32 bit 1 would be 01 00 00 00

// Iterating any number from the back allows to get the non zero MS Byte, and calculate how to pack the data accordingly

// (sizeof(byte) << 3) - __builtin_clz(byte)

// !!!

/*
    Get pow2 bytes needed to store a number
    ————————————————————————————————————————

    #define BYTE_SIZE_32 (sizeof(uint32_t))
    #define BIT_SIZE_32  (sizeof(uint32_t) * 8)

    #define GET_BYTE_SIZE_32(number) (BYTE_SIZE_32 - ( __builtin_clzg(number, (int)BIT_SIZE_32) / 8 ))

    uint32_t get_byte_size(uint32_t number) {
        return GET_BYTE_SIZE_32(number);
    }

    uint32_t check_32_bit_value(uint32_t integer) {
        return (1 << ( BIT_SIZE_32 - __builtin_clzg( GET_BYTE_SIZE_32(integer) - 1, 32))) * (integer != 0);
    }

    uint32_t check_64_bit_value(uint64_t integer) {
        if (integer > 0xFFFFFFFF) {
            return 8;
        } else {
            return check_32_bit_value((uint32_t) integer);
        }
    }
*/

// Declare external definition of the parser array (generated on compilation of .rune files)
extern message_info_t* parser_array[];

/** Get the parser struct of a given message type from its index */
inline message_info_t* get_parser(RUNE_PARSER_INDEX_TYPE index) {
    return parser_array[index - 1];
}

// Header
// ———————

#define CONSTRUCT_HEADER(type, index) (((type & 0x07) << 5) & (index & 0x1F))

// Data
// —————

#define BYTE_SIZE_32 (sizeof(uint32_t))
#define BIT_SIZE_32  (sizeof(uint32_t)  << 3)

#define GET_BYTE_SIZE_32(number) (BYTE_SIZE_32 - ( CLZ(number, (int)BIT_SIZE_32) / 8 ))

// Checks the "power of 2" amount of bytes needed to store a number of bytes (index based, so 0 would be the first byte, 1 the second, and so on). Possible outcomes are: [1, 2, 4, 8, ...]
#define GET_INDEX_PACKAGE_SIZE(index) (1 << ((sizeof(index) << 3) - CLZ(index, 32)))

// Get how many bytes a number will use
#define GET_NUMBER_PACKAGE_SIZE(number) ((number != 0) * (1 << ( BIT_SIZE_32 - CLZ( GET_BYTE_SIZE_32(number) - 1, 32))))

// Checks if a number is smaller than 16, and power of two. Thus the only possible outcomes are: [0, 1, 2, 4, 8]
#define CHECK_IF_SMALL_POWER_OF_TWO(size) (((size) & ((size - 1) | 0xFFFFFFF0)) == 0)

// We can send values 1, 2, 3, 4, & 8 as primitives efficiently
#define CHECK_SENDABLE_PRIMITIVE(size) ((size <= 4) | (size == 8))

// This is calculated on a data index (size - 1). Checks if the number is < 4 OR == 7 (< 5 or 8 of actual size)
#define CHECK_INDEX_SENDABLE_PRIMITIVE(index) (((0xFFFFFFFC & index) == 0) | (index == ( 0x07 /* (8 - 1) - 64 Bit case  */)))

// This transforms a data_size into an encoded array type from the packaging_t enum
// 1 -> 0b000 = 0b000 (PRIMITIVE_BYTE)
// 2 -> 0b001 = 0b001 (PRIMITIVE_SHORT)
// 4 -> 0b010 = 0b010 (PRIMITIVE_INT)
// 8 -> 0b100 = 0b011 (PRIMITIVE_LONG
#define GET_PRIMITIVE_TYPE(data_size) ((BIT_SIZE_32 - CLZ(data_size, (int)BIT_SIZE_32)) - 1)

// This transforms a metadata_size into an encoded array type from the packaging_t enum
// 1 -> 0b00 & 0b100 = 0b100 (ARRAY_SMALL)
// 2 -> 0b01 & 0b100 = 0b101 (ARRAY_SHORT)
// 4 -> 0b10 & 0b100 = 0b110 (ARRAY_LARGE)
#define GET_ARRAY_TYPE(metadata_size) (0b100 & (metadata_size / 2))

// 0x160 -> 0x168 -> 0x16C
size_t encode_message(const uint8_t* struct_bytes, const size_t struct_size, uint8_t* encoded_buffer, const size_t encoded_buffer_size, size_t* encoded_size, const message_info_t* message_parser) {
    ASSERT(struct_bytes != NULL);
    ASSERT(struct_size != 0);
    ASSERT(message_parser != NULL);

    TEST_PRINT("Encoded message");

    const size_t last_index = (message_parser->verification_index != LACKS_VERIFICATION_FIELD) ? message_parser->verification_index : message_parser->largest_field;

    size_t buffer_index = 0;
    size_t field_index = 0;

    do {
        TEST_PRINT("Index is %zu\n", field_index);

        // Get field pointer for easier readability
        const field_info_t* field = &message_parser->field_info[field_index];

        uint32_t metadata_size = 0;
        uint32_t data_size = 0;

        uint8_t header_type = BOOLEAN_TRUE;

        // Check field size - Skipped field indexes have size 0
        if (field->size != 0) {

            // If field has a parser, then it's a submessage, and this function will be called recursively
            if (field->parser_index != NO_PARSER) {
                TEST_PRINT("Substruct\n");
                data_size = get_encoded_size(&struct_bytes[field->offset], field->size, get_parser(field->parser_index));

                // Check that resulting encoded data size is not 0 - Could be if all fields are 0
                if (data_size != 0) {
                    metadata_size = GET_NUMBER_PACKAGE_SIZE(data_size);

                    // Header
                    // ———————

                    header_type = GET_ARRAY_TYPE(metadata_size);

                    encoded_buffer[buffer_index] = CONSTRUCT_HEADER(header_type, field_index);
                    ++buffer_index;

                    // Metadata
                    // —————————

                    memcpy(&encoded_buffer[buffer_index], &data_size, metadata_size);
                    buffer_index += metadata_size;

                    // Recursively call this function
                    // ? Ignore return value ?
                    encode_message(&struct_bytes[field->offset], field->size, &encoded_buffer[buffer_index], encoded_buffer_size - buffer_index, &data_size, get_parser(field->parser_index));

                    buffer_index += data_size;
                }
            } else {

                // Data loop - Done in all cases except submessages
                // —————————————————————————————————————————————————

                const uint8_t* data_pointer = &struct_bytes[field->offset];
                uint32_t data_index         = field->size;

                // Working from the back, find the first non-zero byte, and set its index + 1 as the value of pointer 1
                do {
                    --data_index;

                    if (data_pointer[data_index] != 0) {
                        // Figure if it can be sent as a primitive, not if it actually is.
                        if (CHECK_INDEX_SENDABLE_PRIMITIVE(data_index)) {
                            TEST_PRINT("Primitive\n");
                            size_t temp_data_size = GET_INDEX_PACKAGE_SIZE(data_index);
                            TEST_PRINT("\tData size: %u at data index %u\n", data_size, data_index);

                            // Header
                            // ———————

                            // If boolean value (1) then 'data_size' and 'metadata_size' remain 0, while header_type staying at 'BOOLEAN_TRUE'
                            if (temp_data_size != 1 || data_pointer[data_index] != 1) {
                                data_size = temp_data_size;
                                header_type = GET_PRIMITIVE_TYPE(data_size);
                            }
                        } else {
                            TEST_PRINT("Array\n");
                            data_size = data_index + 1;
                            metadata_size = GET_NUMBER_PACKAGE_SIZE(data_size);
                            TEST_PRINT("\tData size: %u and metadata %u at data index %u\n", data_size, metadata_size, data_index);

                            // Header
                            // ———————

                            header_type = GET_ARRAY_TYPE(metadata_size);
                        }

                        // Header
                        // ———————

                        encoded_buffer[buffer_index] = CONSTRUCT_HEADER(header_type, field_index);
                        ++buffer_index;

                        // Metadata
                        // —————————

                        memcpy(&encoded_buffer[buffer_index], &data_size, metadata_size);
                        buffer_index += metadata_size;

                        // Data
                        // —————

                        memcpy(&encoded_buffer[buffer_index], data_pointer, data_size);
                        buffer_index += data_size;

                        break;
                    }
                } while (data_index != 0);
            }
        }

        ++field_index;
    } while (field_index <= last_index);

    *encoded_size = buffer_index;

    return 0;
}

// 0x74 --> 0x94 / 0xC0
size_t get_encoded_size(const uint8_t* struct_bytes, const size_t struct_size, const message_info_t* message_parser) {
    ASSERT(struct_bytes != NULL);
    ASSERT(struct_size != 0);
    ASSERT(message_parser != NULL);

    TEST_PRINT("Get encoded size\n");

    const size_t last_index; // = (message_parser->verification_index != LACKS_VERIFICATION_FIELD) ? message_parser->verification_index : message_parser->largest_field;

    if (message_parser->verification_index != LACKS_VERIFICATION_FIELD) {
        last_index = message_parser->verification_index;
    } else {
        last_index = message_parser->largest_field;
    }

    size_t index = 0;
    size_t encoded_size = 0;

    do {
        TEST_PRINT("\tIndex is %zu\n", index);

        // Get field pointer for easier readability
        const field_info_t* field = &message_parser->field_info[index];

        uint32_t metadata_size = 0;
        uint32_t data_size = 0;

        if (field->parser_index != NO_PARSER) {
            TEST_PRINT("\tSubstruct\n");
            data_size = get_encoded_size(&struct_bytes[field->offset], field->size, get_parser(field->parser_index));
            metadata_size = GET_NUMBER_PACKAGE_SIZE(data_size);
            TEST_PRINT("\t\tData size: %u and metadata %u\n", data_size, metadata_size);
        } else {

            // Data loop - Done in all cases except submessages
            // —————————————————————————————————————————————————

            const uint8_t* data_pointer = &struct_bytes[field->offset];
            uint32_t data_index         = field->size;

            // Working from the back, find the first non-zero byte, and set its index + 1 as the value of pointer 1
            do {
                --data_index;

                if (data_pointer[data_index] != 0) {
                    // Figure if it can be sent as a primitive, not if it actually is.
                    if (CHECK_INDEX_SENDABLE_PRIMITIVE(data_index)) {
                        TEST_PRINT("\tPrimitive\n");
                        data_size = GET_INDEX_PACKAGE_SIZE(data_index);

                        if (data_pointer[data_index] == 1 && data_size == 1) {
                            data_size = 0;
                            encoded_size += HEADER_SIZE;

                            TEST_PRINT("\t\tData size: %u (BOOL) at data index %u\n", data_size, data_index);
                        } else {
                            TEST_PRINT("\t\tData size: %u at data index %u\n", data_size, data_index);
                        }

                    } else {
                        TEST_PRINT("Array\n");
                        data_size = data_index + 1;
                        metadata_size = GET_NUMBER_PACKAGE_SIZE(data_size);
                        TEST_PRINT("\t\tData size: %u and metadata %u at data index %u\n", data_size, metadata_size, data_index);
                    }
                    break;
                }
            } while (data_index != 0);
        }

        if (data_size != 0) {
            encoded_size += HEADER_SIZE + metadata_size + data_size;
        }

        ++index;
    } while (index <= last_index);

    TEST_PRINT("\n");

    return encoded_size;
}

size_t dummy_function(size_t number) {
    return number;
}
