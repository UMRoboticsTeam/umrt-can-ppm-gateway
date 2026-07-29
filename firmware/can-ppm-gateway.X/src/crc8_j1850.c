#include "crc8_j1850.h"

uint8_t crc8_j1850(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFFu;

    for (uint8_t i = 0u; i < length; i++) {
        crc ^= data[i];

        for (uint8_t bit = 0u; bit < 8u; bit++) {
            if ((crc & 0x80u) != 0u) {
                crc = (uint8_t)((crc << 1) ^ 0x1Du);
            } else {
                crc <<= 1;
            }
        }
    }

    return (uint8_t)(crc ^ 0xFFu);
}
