#ifndef CRSF_DEFINES_H
#define CRSF_DEFINES_H

#include <stdint.h>


#define CRSF_SYNC_BYTE 0xC8
#define CRSF_TYPE_RC_CHANNELS 0x16
#define CRSF_BUFFER_SIZE 256u
#define CRSF_FRAME_SIZE 64
#define CRSF_MASK (CRSF_BUFFER_SIZE - 1u)
#define CRSF_RC_FRAME_LEN 24 // T + 22 payload + CRC
#define CRSF_OFFSET__SYNC_BYTE 0u
#define CRSF_OFFSET__FRAME_LENGTH 1u
#define CRSF_OFFSET__TYPE 2u
#define CRSF_OFFSET__PAYLOAD 3u
#define CRSF_DATA_SIZE 16
#define CRSF_MAX_VALUE 1811
#define CRSF_MIN_VALUE 172
#define CRSF_MID_VALUE (uint32_t)(((CRSF_MAX_VALUE) + (CRSF_MIN_VALUE)) / (2UL))


struct CRSF_TypeDef {
    uint16_t data[CRSF_DATA_SIZE];
    uint8_t frame[CRSF_FRAME_SIZE];
    uint_fast8_t len;
};


#endif // CRSF_DEFINES_H
