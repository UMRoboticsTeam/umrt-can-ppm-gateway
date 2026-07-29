#include "protocol.h"

#include <stddef.h>

#include "board_config.h"
#include "crc8_j1850.h"

#define J1939_R_BIT 25u
#define J1939_DP_BIT 24u

static bool gateway_destination_is_servo_control(uint8_t destination)
{
    return (destination >= GATEWAY_DEST_BASE) &&
           ((uint8_t)(destination - GATEWAY_DEST_BASE) < GATEWAY_SERVO_DEST_COUNT);
}

uint8_t gateway_destination_from_bits(uint8_t address_bits)
{
#if GATEWAY_USE_CAN_ID3
    return (uint8_t)(GATEWAY_DEST_BASE | (address_bits & 0x07u));
#else
    return (uint8_t)(GATEWAY_DEST_BASE | (address_bits & 0x03u));
#endif
}

bool gateway_can_id_matches(uint32_t can_id, uint8_t local_destination)
{
    const uint8_t r = (uint8_t)((can_id >> J1939_R_BIT) & 0x01u);
    const uint8_t dp = (uint8_t)((can_id >> J1939_DP_BIT) & 0x01u);
    const uint8_t pf = (uint8_t)((can_id >> 16) & 0xFFu);
    const uint8_t ps = (uint8_t)((can_id >> 8) & 0xFFu);

    return (r == 0u) && (dp == 0u) && (pf == GATEWAY_J1939_PF) &&
           (ps == local_destination) && gateway_destination_is_servo_control(ps);
}

gateway_parse_result_t gateway_parse_frame(uint32_t can_id,
                                            bool extended,
                                            uint8_t dlc,
                                            const uint8_t data[8],
                                            uint8_t local_destination,
                                            gateway_servo_command_t *command)
{
    uint8_t servo_index;
    uint16_t set_angle_raw;

    if (!extended) {
        return GATEWAY_PARSE_NOT_EXTENDED;
    }

    if (!gateway_can_id_matches(can_id, local_destination)) {
        return GATEWAY_PARSE_IGNORED_ID;
    }

    if ((dlc != 8u) || (data == NULL) || (command == NULL)) {
        return GATEWAY_PARSE_BAD_LENGTH;
    }

    if (crc8_j1850(data, 7u) != data[7]) {
        return GATEWAY_PARSE_BAD_CRC;
    }

    servo_index = data[0];
    set_angle_raw = (uint16_t)data[1] | ((uint16_t)data[2] << 8);

    if (servo_index >= SERVO_CHANNEL_COUNT) {
        return GATEWAY_PARSE_BAD_SERVO;
    }

    if (set_angle_raw > SERVO_SET_ANGLE_MAX_RAW) {
        return GATEWAY_PARSE_BAD_SET_ANGLE;
    }

    command->servo_index = servo_index;
    command->set_angle_raw = set_angle_raw;
    command->message_counter = data[6];
    return GATEWAY_PARSE_OK;
}
