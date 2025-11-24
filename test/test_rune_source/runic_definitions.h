#ifndef RUNE_DEFINITIONS_H
#define RUNE_DEFINITIONS_H

// Configuration dependent definitions
// ————————————————————————————————————

/* These definitions are based on the configurations passed by user to get code generator, such as packing, specific data sections, or other */

#define RUNIC_METADATA 

// Message dependent definitions
// ——————————————————————————————

/* These definitions are dependent on the declared data, and will vary to adapt to accommodate the sizes of the declared data structures */

#define RUNE_FIELD_SIZE_TYPE   size_t
#define RUNE_FIELD_OFFSET_TYPE size_t
#define RUNE_MESSAGE_SIZE_TYPE size_t
#define RUNE_PARSER_INDEX_TYPE size_t
#define RUNE_FIELD_INFO_COUNT 

#endif // RUNIC_DEFINITIONS_H
