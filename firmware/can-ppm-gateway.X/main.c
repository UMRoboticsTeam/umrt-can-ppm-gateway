#include <xc.h>

#include "board.h"
#include "can_pic18f25k83.h"
#include "protocol.h"
#include "servo.h"

//#define _XTAL_FREQ 64000000UL //temporary define for testing


void __interrupt() gateway_isr(void)
{
    if (((PIE4 & 0x01u) != 0u) && ((PIR4 & 0x01u) != 0u)) {
        PIR4 &= (uint8_t)~0x01u;
        servo_timer_isr();
    }
}

void main(void)
{
    uint8_t local_destination;
    can_frame_t frame;
    gateway_servo_command_t command;

    board_init();
    local_destination = board_can_destination_address();
    servo_init();
    can_init(local_destination);
    servo_start();

    INTCON0 &= (uint8_t)~0x20u;
    INTCON0 |= 0x80u;

    while (1) {
//        //Testing Purposes
//                servo_set_angle_raw(1u, 0u); //1.0ms
////                servo_set_angle_raw(0u, 0u); //1.0ms
//                __delay_ms(3000);
//                
//                servo_set_angle_raw(1u, 32000u); //1.5ms
////                servo_set_angle_raw(0u, 32000u); //1.5ms
//                __delay_ms(3000);
//                
//                servo_set_angle_raw(1u, 64000u); //2.0ms
////                servo_set_angle_raw(0u, 64000u); //2.0ms
//                __delay_ms(3000);
        
        if (can_receive(&frame)) {
            if (gateway_parse_frame(frame.id,
                                    frame.extended,
                                    frame.dlc,
                                    frame.data,
                                    local_destination,
                                    &command) == GATEWAY_PARSE_OK) {
                servo_set_angle_raw(command.servo_index, command.set_angle_raw);
            }
        }
    }
}
