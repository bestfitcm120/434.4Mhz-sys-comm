/*
 * packet.c  -  radio frame builder
 */
#include "config.h"
#include "packet.h"

uint8_t packet_checksum(const char *payload, uint8_t len)
{
    uint16_t sum = len;

    for (uint8_t i = 0; i < len; i++) {
        sum += (uint8_t)payload[i];
    }
    return (uint8_t)(sum % PACKET_CSUM_MOD);
}

uint8_t packet_build(uint8_t *out, const char *payload, uint8_t len)
{
    uint8_t n = 0;

    if (len > MAX_MSG_LEN) {
        len = MAX_MSG_LEN;
    }

    for (uint8_t i = 0; i < PACKET_PREAMBLE_LEN; i++) {
        out[n++] = PACKET_PREAMBLE_BYTE;
    }
    out[n++] = PACKET_SYNC;
    out[n++] = len;
    for (uint8_t i = 0; i < len; i++) {
        out[n++] = (uint8_t)payload[i];
    }
    out[n++] = packet_checksum(payload, len);

    return n;
}
