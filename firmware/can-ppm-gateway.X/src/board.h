#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

void board_init(void);
uint8_t board_read_address_bits(void);
uint8_t board_can_destination_address(void);

#endif
