#ifndef ENCODE_H
#define ENCODE_H

#include "rune.h"

// Functions
// ——————————

/**
 * @brief Calculate the encoded size of the message with the current values
 *
 * @param  struct_bytes Pointer to the message struct of which to calculate the encoded size
 * @param  descriptor   Pointer to the message descriptor struct, which describer how to parse the message struct
 * @return size_t       Calculated encoded size of the message struct
 */
size_t rune_encoded_size(const uint8_t* struct_bytes, const rune_descriptor_t* descriptor, const bool encode_clearance);

/**
 * @brief Rune encode a message struct, placing the encoded result in the provided buffer
 *
 * @param  struct_bytes   Pointer to the message struct to be Rune encoded
 * @param  encoded_buffer Pointer to the buffer where the encoded message will be stored
 * @param  buffer_size    Byte size of the encoded buffer
 * @param  encoded_size   Pointer to the resulting byte size of the encoded message
 * @param  descriptor     Pointer to the message descriptor struct, which describer how to parse the message struct
 * @return rune_status_t  Returns @c RUNE_SUCCESS if the encoding is successful, or a error value from the @c rune_status_t enum if not
 */
rune_status_t rune_encode(const uint8_t* struct_bytes, uint8_t* encoded_buffer, const size_t buffer_size, size_t* encoded_size, const rune_descriptor_t* descriptor, const bool encode_clearance);

#endif // ENCODE_H
