#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

void servo_init(void);
void servo_start(void);
void servo_set_angle_raw(uint8_t channel, uint16_t set_angle_raw);
void servo_timer_isr(void);

#endif
