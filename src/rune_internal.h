#ifndef RUNE_INTERNAL_H
#define RUNE_INTERNAL_H

// Internal definitions
// —————————————————————

#define RUNE_FIELD_INDEX_BITS  0x1F
#define RUNE_PACKAGING_BITS    0xE0
#define RUNE_STATUS_ERROR_MASK 0x7F

// Inclusions
// ———————————

// Include standard headers
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __has_include
    #if __has_include ("runic_definitions.h")
        #include "runic_definitions.h"
    #else
    #define RUNE_FIELD_INFO_COUNT
        #define RUNE_FIELD_OFFSET_TYPE size_t
        #define RUNE_FIELD_SIZE_TYPE   size_t
        #define RUNE_MESSAGE_SIZE_TYPE size_t
        #define RUNE_PARSER_INDEX_TYPE size_t
        #define RUNIC_METADATA
        // Issue warning, as all values were defaulted above
        #warning "No runic definitions header found for \"rune.h\". All settings will revert to default"
    #endif
#else
    // Include without check
    #include "runic_definitions.h"
#endif

#include "rune_operations.h"

#endif // RUNE_INTERNAL_H
