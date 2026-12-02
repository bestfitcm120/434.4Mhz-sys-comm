/*
 * packet.h  -  radio frame builder
 *
 * Frame layout (Manchester-encoded MSB-first at RF_BITRATE):
 *
 *   [0xFF x4] [0xAA x2] [0x2D 0xD4] [LEN] [SEQ] [PAYLOAD ... LEN bytes] [CRC_HI CRC_LO]
 *
 * CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF) over [LEN, SEQ, PAYLOAD...].
 */
#ifndef TX_PACKET_H
#define TX_PACKET_H

#include <stdint.h>

/* CRC-16/CCITT-FALSE over 'len' bytes. */
uint16_t packet_crc16(const uint8_t *data, uint8_t len);

/* Build a complete frame into 'out' (must hold PACKET_MAX_SIZE bytes).
 * 'len' is clamped to MAX_MSG_LEN.
 * Returns the total number of bytes to transmit (0 if len == 0). */
uint8_t packet_build(uint8_t *out, uint8_t seq, const char *payload, uint8_t len);

#endif /* TX_PACKET_H */
