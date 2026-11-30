/*
 * packet.h  -  radio frame builder
 *
 * Frame layout (all bytes sent through the UART at 2400 baud 8N1):
 *
 *   [0xAA x8] [0x7E] [LEN] [PAYLOAD ... LEN bytes] [CHECKSUM]
 *
 * CHECKSUM = (LEN + sum of payload bytes) % 126
 */
#ifndef TX_PACKET_H
#define TX_PACKET_H

#include <stdint.h>

/* Checksum for a payload of 'len' bytes. */
uint8_t packet_checksum(const char *payload, uint8_t len);

/* Build a complete frame into 'out' (must hold PACKET_MAX_SIZE bytes).
 * 'len' is clamped to MAX_MSG_LEN.
 * Returns the total number of bytes to transmit. */
uint8_t packet_build(uint8_t *out, const char *payload, uint8_t len);

#endif /* TX_PACKET_H */
