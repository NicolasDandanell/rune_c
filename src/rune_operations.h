#ifndef RUNE_OPERATIONS_H
#define RUNE_OPERATIONS_H

// Runtime
// ————————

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

// Clear memory buffer
// ————————————————————

/**
 * @brief Clear memory area, setting it all to 0x00. Will use either memset or own implementation depending on whether the RUNE_NO_STD_LIB flag is set
 * @note  Unknown fields will not clear anything, as their size is zero, so data_start == data_end
 */
#define RUNE_CLEAR_MEMORY(data_start, data_end) memset(data_start, 0x00, data_end - data_start)

// Count leading zeroes
// —————————————————————

// Fallback value is the one used if the value is 0

#ifdef __builtin_clzg
    /** Count Leading Zero bits in 32 bit number */
    #define RUNE_CLZ(value, fallback) __builtin_clzg(value, fallback)
#else
    /** Count Leading Zero bits in 32 bit number */
    #define RUNE_CLZ(value, fallback) __builtin_clz(value)
#endif


// Count trailing zeroes
// ——————————————————————

#ifdef __builtin_ctzg
    /** Count Trailing Zero bits in 32 bit number */
    #define RUNE_CTZ(value, fallback) __builtin_ctzg(value, fallback)
#else
    /** Count Trailing Zero bits in 32 bit number */
    #define RUNE_CTZ(value, fallback) __builtin_ctz(value)
#endif

// Could bit "Population" (How many bits in an int are set to 1)
// ——————————————————————————————————————————————————————————————

#ifdef __builtin_popcount
    /**  */
    #define RUNE_POPCOUNT(integer) __builtin_popcount(integer)
#else
    /**  */
    static inline uint32_t rune_popcount32(uint32_t x) {
        x = x - ((x >> 1) & 0x55555555u);
        x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
        x = (x + (x >> 4)) & 0x0F0F0F0Fu;
        x = x * 0x01010101u;
        return x >> 24;
    }
#define RUNE_POPCOUNT(integer) rune_popcount32(integer)
#endif

// Message field operations
// —————————————————————————

/**
 * @brief Get the index of the submessage descriptor list that contains this field's entry
 * @note  Calling this on an field that is not a submessage will return the index of the next submessage instead
 */
#define DESCRIPTOR_INDEX(descriptor, index) RUNE_POPCOUNT(descriptor->descriptor_flags & ((1 << index) - 1))

/** @brief Returns a boolean describing if the field index is a submessage  */
#define FIELD_IS_SUBMESSAGE(descriptor, index) ((descriptor->descriptor_flags & (1 << index)) != 0)

#endif // RUNE_OPERATIONS_H
