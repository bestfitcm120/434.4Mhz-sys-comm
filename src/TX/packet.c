/*
 * packet.c  -  radio frame builder
 */
#include "config.h"
#include "packet.h"

uint16_t packet_crc16(const uint8_t *data, uint8_t len)
{
    uint16_t crc = 0xFFFFU;

    for (uint8_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 0x8000U) {
                crc = (uint16_t)((crc << 1) ^ 0x1021U);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

uint8_t packet_build(uint8_t *out, uint8_t seq, const char *payload, uint8_t len)
{
    uint8_t n = 0;
    uint8_t hdr_start;
    uint16_t crc;

    if (len == 0) {
        return 0;
    }
    if (len > MAX_MSG_LEN) {
        len = MAX_MSG_LEN;
    }

    for (uint8_t i = 0; i < RF_PREAMBLE_ONES_LEN; i++) {
        out[n++] = 0xFFU;
    }
    for (uint8_t i = 0; i < RF_PREAMBLE_ALT_LEN; i++) {
        out[n++] = 0xAAU;
    }
    out[n++] = RF_SYNC_HI;
    out[n++] = RF_SYNC_LO;

    hdr_start = n;
    out[n++] = len;
    out[n++] = seq;
    for (uint8_t i = 0; i < len; i++) {
        out[n++] = (uint8_t)payload[i];
    }

    crc = packet_crc16(&out[hdr_start], (uint8_t)(2U + len));
    out[n++] = (uint8_t)(crc >> 8);
    out[n++] = (uint8_t)(crc & 0xFFU);

    return n;
}
