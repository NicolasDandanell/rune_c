#ifndef RUNE_OPERATIONS_H
#define RUNE_OPERATIONS_H

#include <stdint.h>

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
 * @brief Clear memory area, setting it all to 0x00. Used instead of memset(0x00) in case no std library is required
 * @note  Unknown fields will not clear anything, as their size is zero, so data_start == data_end
 */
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



#define DESCRIPTOR_INDEX(descriptor, index) RUNE_POPCOUNT(descriptor->descriptor_flags & ((1 << index) - 1))

#define FIELD_IS_SUBMESSAGE(descriptor, index) ((descriptor->descriptor_flags & (1 << index)) != 0)



/*
    y = __CLZ(x);          // ARM Cortex-M3/M4, IAR compiler (CMSIS standard)
    y = __clz(x);          // ARM Cortex-M3/M4, ARM-KEIL compiler
    y = __builtin_clz(x);  // ARM Cortex-M3/M4, GNU-ARM compiler
    y = _clz(x);           // PIC32 (MIPS), XC32 compiler

    !!! ALLEGED !!! portable standard C clz() implementation'

    static inline unsigned clz32(uint32_t x) {
        if (x == 0) return 32;
        unsigned n = 0;
        if ((x >> 16) == 0) { n += 16; x <<= 16; }
        if ((x >> 24) == 0) { n += 8; x <<= 8; }
        if ((x >> 28) == 0) { n += 4; x <<= 4; }
        if ((x >> 30) == 0) { n += 2; x <<= 2; }
        n += ((x >> 31) == 0);
        return n;
    }

    // Alternative with lookup table

    static inline uint32_t CLZ2(uint32_t x) {
        static uint8_t const clz_lkup[] = {
            32U, 31U, 30U, 30U, 29U, 29U, 29U, 29U,
            28U, 28U, 28U, 28U, 28U, 28U, 28U, 28U
        };
        uint32_t n;

        if (x >= (1U << 16)) {
            if (x >= (1U << 24)) {
                if (x >= (1 << 28)) {
                    n = 28U;
                }
                else {
                    n = 24U;
                }
            }
            else {
                if (x >= (1U << 20)) {
                    n = 20U;
                }
                else {
                    n = 16U;
                }
            }
        }
        else {
            if (x >= (1U << 8)) {
                if (x >= (1U << 12)) {
                    n = 12U;
                }
                else {
                    n = 8U;
                }
            }
            else {
                if (x >= (1U << 4)) {
                    n = 4U;
                }
                else {
                    n = 0U;
                }
            }
        }
        return (uint32_t)clz_lkup[x >> n] - n;
    }
*/

/*
    unsigned int v;      // 32-bit word input to count zero bits on right
    unsigned int c = 32; // c will be the number of zero bits on the right
    v &= -(signed int)v;
    if (v) c--;
    if (v & 0x0000FFFF) c -= 16;
    if (v & 0x00FF00FF) c -= 8;
    if (v & 0x0F0F0F0F) c -= 4;
    if (v & 0x33333333) c -= 2;
    if (v & 0x55555555) c -= 1;
*/

// Count bit "population"
// ———————————————————————


// __builtin_popcount()

/*
    static inline unsigned popcount32(uint32_t x) {
        x = x - ((x >> 1) & 0x55555555u);
        x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
        x = (x + (x >> 4)) & 0x0F0F0F0Fu;
        x = x * 0x01010101u;
        return x >> 24;
    }
*/

#endif // RUNE_OPERATIONS_H
