#ifndef DECODE_H
#define DECODE_H

#include "rune.h"

// Functions
// ——————————

/**
 * @brief Decode message as the absolute message, clearing all fields and then decoding as pristine
 *
 * @note    Null terminated messages are valid, and will parse normally even if the rest of the buffer is filled with data
 * @warning Encountering an error will mean that a half-parsed message will be returned though the @c resulting_message pointer
 *
 * @param encoded_buffer    Raw pointer to the encoded buffer containing message
 * @param buffer_size       Size of the buffer containing the encoded message
 * @param resulting_message Raw byte pointer to the resulting message struct
 * @param descriptor        Pointer to the descriptor struct of the message type
 * @return rune_status_t    Returns a value from the @c rune_status_t enum, with RUNE_SUCCESS (0) meaning that all parsing was successful, and any other value meaning an issue was encountered
 */
rune_status_t rune_decode_absolute(const uint8_t* encoded_buffer, const size_t buffer_size, uint8_t* resulting_message, const rune_descriptor_t* descriptor);

/**
 * @brief Decode message as a delta to the current value, meaning fields present will overwrite current values and the remaining will remain as is
 *
 * @note Null terminated messages are valid, and will parse normally even if the rest of the buffer is filled with data
 * @warning Encountering an error will mean that a half-parsed message will be returned though the @c resulting_message pointer
 *
 * @param encoded_buffer    Raw pointer to the encoded message bytes
 * @param buffer_size       Size of the encoded message
 * @param resulting_message Raw byte pointer to the resulting message struct
 * @param descriptor        Pointer to the descriptor struct of the message type
 * @return rune_status_t    Returns a value from the @c rune_status_t enum, with RUNE_SUCCESS (0) meaning that all parsing was successful, and any other value meaning an issue was encountered
 */
rune_status_t rune_decode_delta(const uint8_t* encoded_buffer, const size_t buffer_size, uint8_t* resulting_message, const rune_descriptor_t* descriptor);

/**
 * @brief Decode the message assuming that all fields of the message have their default initial value
 *
 * @note Null terminated messages are valid, and will parse normally even if the rest of the buffer is filled with data
 * @warning Encountering an error will mean that a half-parsed message will be returned though the @c resulting_message pointer
 *
 * @param encoded_buffer    Raw pointer to the encoded message bytes
 * @param buffer_size       Size of the encoded message
 * @param resulting_message Raw byte pointer to the resulting message struct
 * @param descriptor        Pointer to the descriptor struct of the message type
 * @return rune_status_t    Returns a value from the @c rune_status_t enum, with RUNE_SUCCESS (0) meaning that all parsing was successful, and any other value meaning an issue was encountered
 */
rune_status_t rune_decode_pristine(const uint8_t* message_bytes, const size_t message_size, uint8_t* resulting_message, const rune_descriptor_t* descriptor);

/**
 * @brief Decode and extract the message verifier, and return the buffer index at which the data to be verified starts at.
 *
 * @param encoded_buffer Raw pointer to the encoded message bytes
 * @param buffer_size    Size of the encoded message
 * @param verifier       Raw byte pointer to an allocation of the verifier data type
 * @param verifier_size  Pointer to the encoded_buffer index at which the data to be verified starts at
 * @param descriptor     Pointer to the descriptor struct of the message type
 * @return rune_status_t Returns a value from the @c rune_status_t enum, with RUNE_SUCCESS (0) meaning that all parsing was successful, and any other value meaning an issue was encountered
 */
rune_status_t rune_extract_verifier(const uint8_t* encoded_buffer, const size_t buffer_size, uint8_t* verifier, size_t* verifier_size, const rune_descriptor_t* descriptor);

#endif // DECODE_H
