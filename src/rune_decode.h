#ifndef DECODE_H
#define DECODE_H

#include "protocol.h"

// Functions
// ——————————

size_t decode_message_pristine(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser);
size_t decode_message_absolute(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser);
size_t decode_message_delta(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const message_info_t* message_parser);

size_t get_verification_position(const uint8_t* message_bytes, const size_t message_size, size_t* verification_position);

#endif // DECODE_H
