#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t servo_index;
    uint16_t set_angle_raw;
    uint8_t message_counter;
} gateway_servo_command_t;

typedef enum {
    GATEWAY_PARSE_OK = 0,
    GATEWAY_PARSE_IGNORED_ID,
    GATEWAY_PARSE_NOT_EXTENDED,
    GATEWAY_PARSE_BAD_LENGTH,
    GATEWAY_PARSE_BAD_CRC,
    GATEWAY_PARSE_BAD_SERVO,
    GATEWAY_PARSE_BAD_SET_ANGLE
} gateway_parse_result_t;

uint8_t gateway_destination_from_bits(uint8_t address_bits);
bool gateway_can_id_matches(uint32_t can_id, uint8_t local_destination);
gateway_parse_result_t gateway_parse_frame(uint32_t can_id,
                                            bool extended,
                                            uint8_t dlc,
                                            const uint8_t data[8],
                                            uint8_t local_destination,
                                            gateway_servo_command_t *command);

#endif
