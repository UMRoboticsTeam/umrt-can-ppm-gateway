#include "board.h"

#include <xc.h>

#include "board_config.h"
#include "protocol.h"

//one bit mask for each PORTC pin
#define RC0_MASK 0x01u
#define RC1_MASK 0x02u
#define RC2_MASK 0x04u
#define RC3_MASK 0x08u
#define RC4_MASK 0x10u
#define RC5_MASK 0x20u
#define RC6_MASK 0x40u
#define RC7_MASK 0x80u

//Peripheral Pin Select (PPS)
//Lets PIC connect an internal peripheral to a physical pin
static void pps_unlock(void)
{
    PPSLOCK = 0x55u;
    PPSLOCK = 0xAAu;
    PPSLOCKbits.PPSLOCKED = 0u;
}

static void pps_lock(void)
{
    PPSLOCK = 0x55u;
    PPSLOCK = 0xAAu;
    PPSLOCKbits.PPSLOCKED = 1u;
}

//Function called when the PIC starts
void board_init(void)
{
    OSCCON1 = 0x60u; //selects high-freq internal oscillator (HFINTOSC)
    OSCFRQ = 0x08u; //selects 64 MHz for the internal oscillator
    
    //OSCSTAT is the HFOR flag which becomes 1 when HFINTOSC is ready
    while ((OSCSTAT & 0x40u) == 0u) {
        ;
    }
    
    //Sets all PORTA, PORTB, PORTC, pins to digital mode
    ANSELA = 0x00u;
    ANSELB = 0x00u;
    ANSELC = 0x00u;
    
    //Any output pins will begin low
    LATA = 0x00u;
    LATB = 0x00u;
    LATC = 0x00u;
    
    //Inputs
    TRISA = 0xFFu;
    TRISB = 0xFFu;
    TRISC = (uint8_t)(RC4_MASK | RC5_MASK | RC6_MASK | RC7_MASK); //not include are outputs
    
    ODCONC = 0x00u; //allows outputs to actively drive both high and low
    WPUC = (uint8_t)(RC4_MASK | RC5_MASK | RC6_MASK); //enable weak pull-up resistors

    pps_unlock();
    CANRXPPS = 0x17u; /* RC7 */
    RC0PPS = 0x33u;  /* CANTX0 */
    RC1PPS = 0x00u;
    RC2PPS = 0x00u;
    RC3PPS = 0x00u;
    pps_lock();
}

//Reads the Address Switches
uint8_t board_read_address_bits(void)
{
    uint8_t bits = 0u;
    const uint8_t portc = PORTC;

    if ((portc & RC6_MASK) == 0u) {
        bits |= 0x01u;
    }
    if ((portc & RC5_MASK) == 0u) {
        bits |= 0x02u;
    }
#if GATEWAY_USE_CAN_ID3
    if ((portc & RC4_MASK) == 0u) {
        bits |= 0x04u;
    }
#endif

    return bits;
}

uint8_t board_can_destination_address(void)
{
    return gateway_destination_from_bits(board_read_address_bits());
}
