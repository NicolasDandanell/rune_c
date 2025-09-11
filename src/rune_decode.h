#ifndef DECODE_H
#define DECODE_H

#include "rune.h"

// Functions
// ——————————

rune_status_t decode_message_pristine(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const rune_message_info_t* message_parser);
rune_status_t decode_message_absolute(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const rune_message_info_t* message_parser);
rune_status_t decode_message_delta(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const rune_message_info_t* message_parser);

rune_status_t decode_verification(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_field, const rune_message_info_t* message_parser, const uint8_t** verification_end_pointer);

#endif // DECODE_H
