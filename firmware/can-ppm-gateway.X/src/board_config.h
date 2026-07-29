#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include <stdint.h>

#define _XTAL_FREQ 64000000UL

//CAN control PF byte
#define GATEWAY_J1939_PF 0xEFu
//First servo destination address
#define GATEWAY_DEST_BASE 0x68u
//number of servo destination IDs
#define GATEWAY_SERVO_DEST_COUNT 8u
//enables the third address switch
#define GATEWAY_USE_CAN_ID3 1u

//number of servo outputs currently active
#define SERVO_CHANNEL_COUNT 2u
#define SERVO_CHANNEL_MAX 3u
#define SERVO_FRAME_US 20000u

//Pulse width for servo movement
#define SERVO_MIN_US 1000u
#define SERVO_CENTER_US 1500u
#define SERVO_MAX_US 2000u


#define SERVO_SET_ANGLE_100_RAW 64000u
#define SERVO_SET_ANGLE_MAX_RAW 64255u

/*
 * CAN timing for FOSC = 64 MHz, 16 TQ/bit:
 * Sync = 1 TQ, Prop = 4 TQ, Phase1 = 8 TQ, Phase2 = 3 TQ.
 * Default BRP=3 gives 500 kbit/s.
 */
#define CAN_BRGCON1_VALUE 0x03u
#define CAN_BRGCON2_VALUE 0xBBu
#define CAN_BRGCON3_VALUE 0x82u

#if SERVO_CHANNEL_COUNT > SERVO_CHANNEL_MAX
#error "SERVO_CHANNEL_COUNT cannot exceed the three routed PPM outputs."
#endif

#endif
