#ifndef CAN_PIC18F25K83_H
#define CAN_PIC18F25K83_H

#include <stdbool.h>
#include <stdint.h>

//represents one received CAN frame
typedef struct {
    uint32_t id;
    uint8_t dlc;
    uint8_t data[8];
    bool extended;
} can_frame_t;

void can_init(uint8_t local_destination);
bool can_receive(can_frame_t *frame);

#endif
