#include "can_pic18f25k83.h"

#include <stddef.h>
#include <xc.h>

#include "board_config.h"

#define CAN_REQOP_CONFIG 0x80u
#define CAN_REQOP_NORMAL 0x00u
#define CAN_OPMODE_MASK 0xE0u
#define CAN_RXFUL_MASK 0x80u
#define CAN_EXIDE_MASK 0x08u
#define CAN_RXB0IF_MASK 0x01u
#define CAN_RXB1IF_MASK 0x02u

typedef struct {
    uint8_t sidh;
    uint8_t sidl;
    uint8_t eidh;
    uint8_t eidl;
} can_id_regs_t;

static can_id_regs_t pack_extended_id(uint32_t id, bool set_exide)
{
    can_id_regs_t regs;

    id &= 0x1FFFFFFFul;
    regs.sidh = (uint8_t)(id >> 21);
    regs.sidl = (uint8_t)(((id >> 18) & 0x07u) << 5);
    if (set_exide) {
        regs.sidl |= CAN_EXIDE_MASK;
    }
    regs.sidl |= (uint8_t)((id >> 16) & 0x03u);
    regs.eidh = (uint8_t)(id >> 8);
    regs.eidl = (uint8_t)id;

    return regs;
}

static uint32_t unpack_extended_id(uint8_t sidh, uint8_t sidl, uint8_t eidh, uint8_t eidl)
{
    uint32_t id = 0u;

    id |= ((uint32_t)sidh) << 21;
    id |= ((uint32_t)(sidl >> 5) & 0x07u) << 18;
    id |= ((uint32_t)(sidl & 0x03u)) << 16;
    id |= ((uint32_t)eidh) << 8;
    id |= eidl;

    return id & 0x1FFFFFFFul;
}

static void can_request_mode(uint8_t mode)
{
    CANCON = (uint8_t)((CANCON & 0x1Fu) | mode);
    while ((CANSTAT & CAN_OPMODE_MASK) != mode) {
        ;
    }
}

#define LOAD_FILTER(n, regs)          \
    do {                              \
        RXF##n##SIDH = (regs).sidh;   \
        RXF##n##SIDL = (regs).sidl;   \
        RXF##n##EIDH = (regs).eidh;   \
        RXF##n##EIDL = (regs).eidl;   \
    } while (0)

static void load_acceptance_filter(uint8_t local_destination)
{
    const uint32_t filter_id = ((uint32_t)GATEWAY_J1939_PF << 16) |
                               ((uint32_t)local_destination << 8);
    const uint32_t mask_id = (1ul << 25) | (1ul << 24) | (0xFFul << 16) |
                             (0xFFul << 8);
    const can_id_regs_t filter = pack_extended_id(filter_id, true);
    const can_id_regs_t mask = pack_extended_id(mask_id, false);

    RXM0SIDH = mask.sidh;
    RXM0SIDL = mask.sidl;
    RXM0EIDH = mask.eidh;
    RXM0EIDL = mask.eidl;

    RXM1SIDH = mask.sidh;
    RXM1SIDL = mask.sidl;
    RXM1EIDH = mask.eidh;
    RXM1EIDL = mask.eidl;

    LOAD_FILTER(0, filter);
    LOAD_FILTER(1, filter);
    LOAD_FILTER(2, filter);
    LOAD_FILTER(3, filter);
    LOAD_FILTER(4, filter);
    LOAD_FILTER(5, filter);
}

void can_init(uint8_t local_destination)
{
    can_request_mode(CAN_REQOP_CONFIG);

    ECANCON = 0x00u;
    CIOCON = 0x00u;

    BRGCON1 = CAN_BRGCON1_VALUE;
    BRGCON2 = CAN_BRGCON2_VALUE;
    BRGCON3 = CAN_BRGCON3_VALUE;

    load_acceptance_filter(local_destination);

    RXB0CON = 0x04u;
    RXB1CON = 0x00u;
    PIR5 = 0x00u;
    PIE5 = 0x00u;

    can_request_mode(CAN_REQOP_NORMAL);
}

static void read_rxb0(can_frame_t *frame)
{
    frame->extended = (RXB0SIDL & CAN_EXIDE_MASK) != 0u;
    frame->id = unpack_extended_id(RXB0SIDH, RXB0SIDL, RXB0EIDH, RXB0EIDL);
    frame->dlc = (uint8_t)(RXB0DLC & 0x0Fu);
    frame->data[0] = RXB0D0;
    frame->data[1] = RXB0D1;
    frame->data[2] = RXB0D2;
    frame->data[3] = RXB0D3;
    frame->data[4] = RXB0D4;
    frame->data[5] = RXB0D5;
    frame->data[6] = RXB0D6;
    frame->data[7] = RXB0D7;

    RXB0CON &= (uint8_t)~CAN_RXFUL_MASK;
    PIR5 &= (uint8_t)~CAN_RXB0IF_MASK;
}

static void read_rxb1(can_frame_t *frame)
{
    frame->extended = (RXB1SIDL & CAN_EXIDE_MASK) != 0u;
    frame->id = unpack_extended_id(RXB1SIDH, RXB1SIDL, RXB1EIDH, RXB1EIDL);
    frame->dlc = (uint8_t)(RXB1DLC & 0x0Fu);
    frame->data[0] = RXB1D0;
    frame->data[1] = RXB1D1;
    frame->data[2] = RXB1D2;
    frame->data[3] = RXB1D3;
    frame->data[4] = RXB1D4;
    frame->data[5] = RXB1D5;
    frame->data[6] = RXB1D6;
    frame->data[7] = RXB1D7;

    RXB1CON &= (uint8_t)~CAN_RXFUL_MASK;
    PIR5 &= (uint8_t)~CAN_RXB1IF_MASK;
}

bool can_receive(can_frame_t *frame)
{
    if (frame == NULL) {
        return false;
    }

    if ((RXB0CON & CAN_RXFUL_MASK) != 0u) {
        read_rxb0(frame);
        return true;
    }

    if ((RXB1CON & CAN_RXFUL_MASK) != 0u) {
        read_rxb1(frame);
        return true;
    }

    return false;
}
