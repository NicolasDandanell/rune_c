#ifndef ENCODE_H
#define ENCODE_H

#include "rune.h"

// Functions
// ——————————

size_t get_encoded_size(const uint8_t* struct_bytes, const size_t struct_size, const rune_message_info_t* message_parser);

#endif // ENCODE_H