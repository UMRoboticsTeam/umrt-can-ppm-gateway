#include "servo.h"

#include <xc.h>

#include "board_config.h"

#define SERVO_TIMER_TICKS_PER_US 2u
#define SERVO_FRAME_TICKS ((uint16_t)(SERVO_FRAME_US * SERVO_TIMER_TICKS_PER_US))
#define SERVO_MIN_TICKS ((uint16_t)(SERVO_MIN_US * SERVO_TIMER_TICKS_PER_US))
#define SERVO_CENTER_TICKS ((uint16_t)(SERVO_CENTER_US * SERVO_TIMER_TICKS_PER_US))
#define SERVO_RANGE_TICKS ((uint16_t)((SERVO_MAX_US - SERVO_MIN_US) * SERVO_TIMER_TICKS_PER_US))

static const uint8_t servo_masks[SERVO_CHANNEL_MAX] = {0x02u, 0x04u, 0x08u};

static volatile uint16_t servo_pulse_ticks[SERVO_CHANNEL_MAX] = {
    SERVO_CENTER_TICKS,
    SERVO_CENTER_TICKS,
    SERVO_CENTER_TICKS,
};
static volatile uint8_t active_channel = 0u;
static volatile uint16_t frame_used_ticks = 0u;
static volatile uint8_t waiting_for_frame_gap = 0u;

static uint16_t set_angle_to_ticks(uint16_t set_angle_raw)
{
    uint32_t ticks;

    if (set_angle_raw > SERVO_SET_ANGLE_100_RAW) {
        set_angle_raw = SERVO_SET_ANGLE_100_RAW;
    }

    ticks = SERVO_MIN_TICKS;
    ticks += ((uint32_t)set_angle_raw * SERVO_RANGE_TICKS) / SERVO_SET_ANGLE_100_RAW;

    return (uint16_t)ticks;
}

static void timer1_schedule_ticks(uint16_t ticks)
{
    uint16_t reload;

    if (ticks < 2u) {
        ticks = 2u;
    }
    reload = (uint16_t)(0u - ticks);

    T1CON &= (uint8_t)~0x01u;
    TMR1H = (uint8_t)(reload >> 8);
    TMR1L = (uint8_t)reload;
    PIR4 &= (uint8_t)~0x01u;
    T1CON |= 0x01u;
}

static void start_channel(uint8_t channel)
{
    if (channel < SERVO_CHANNEL_COUNT) {
        active_channel = channel;
        LATC |= servo_masks[channel];
        timer1_schedule_ticks(servo_pulse_ticks[channel]);
        return;
    }

    waiting_for_frame_gap = 1u;
    if (frame_used_ticks >= SERVO_FRAME_TICKS) {
        timer1_schedule_ticks(2u);
    } else {
        timer1_schedule_ticks((uint16_t)(SERVO_FRAME_TICKS - frame_used_ticks));
    }
}

void servo_init(void)
{
    LATC &= (uint8_t)~(0x02u | 0x04u | 0x08u);

    T1CON = 0x00u;
    T1GCON = 0x00u;
    T1CLK = 0x01u;
    TMR1H = 0x00u;
    TMR1L = 0x00u;
    T1CON = 0x32u;

    PIR4 &= (uint8_t)~0x01u;
    PIE4 |= 0x01u;
}

void servo_start(void)
{
    frame_used_ticks = 0u;
    waiting_for_frame_gap = 0u;
    LATC &= (uint8_t)~(0x02u | 0x04u | 0x08u);
    start_channel(0u);
}

void servo_set_angle_raw(uint8_t channel, uint16_t set_angle_raw)
{
    const uint16_t ticks = set_angle_to_ticks(set_angle_raw);
    const uint8_t gie = (uint8_t)(INTCON0 & 0x80u);

    if (channel >= SERVO_CHANNEL_COUNT) {
        return;
    }

    INTCON0 &= (uint8_t)~0x80u;
    servo_pulse_ticks[channel] = ticks;
    INTCON0 |= gie;
}

void servo_timer_isr(void)
{
    uint16_t pulse_ticks;

    if (waiting_for_frame_gap != 0u) {
        waiting_for_frame_gap = 0u;
        frame_used_ticks = 0u;
        start_channel(0u);
        return;
    }

    LATC &= (uint8_t)~servo_masks[active_channel];
    pulse_ticks = servo_pulse_ticks[active_channel];
    frame_used_ticks = (uint16_t)(frame_used_ticks + pulse_ticks);
    start_channel((uint8_t)(active_channel + 1u));
}
