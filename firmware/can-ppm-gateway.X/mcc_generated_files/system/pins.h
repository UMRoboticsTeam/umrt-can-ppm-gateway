/**
 * Generated Pins header File
 * 
 * @file pins.h
 * 
 * @defgroup  pinsdriver Pins Driver
 * 
 * @brief This is generated driver header for pins. 
 *        This header file provides APIs for all pins selected in the GUI.
 *
 * @version Driver Version  3.1.1
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#ifndef PINS_H
#define PINS_H

#include <xc.h>

#define INPUT   1
#define OUTPUT  0

#define HIGH    1
#define LOW     0

#define ANALOG      1
#define DIGITAL     0

#define PULL_UP_ENABLED      1
#define PULL_UP_DISABLED     0

// get/set RC0 aliases
#define canTxPin_TRIS                 TRISCbits.TRISC0
#define canTxPin_LAT                  LATCbits.LATC0
#define canTxPin_PORT                 PORTCbits.RC0
#define canTxPin_WPU                  WPUCbits.WPUC0
#define canTxPin_OD                   ODCONCbits.ODCC0
#define canTxPin_ANS                  ANSELCbits.ANSELC0
#define canTxPin_SetHigh()            do { LATCbits.LATC0 = 1; } while(0)
#define canTxPin_SetLow()             do { LATCbits.LATC0 = 0; } while(0)
#define canTxPin_Toggle()             do { LATCbits.LATC0 = ~LATCbits.LATC0; } while(0)
#define canTxPin_GetValue()           PORTCbits.RC0
#define canTxPin_SetDigitalInput()    do { TRISCbits.TRISC0 = 1; } while(0)
#define canTxPin_SetDigitalOutput()   do { TRISCbits.TRISC0 = 0; } while(0)
#define canTxPin_SetPullup()          do { WPUCbits.WPUC0 = 1; } while(0)
#define canTxPin_ResetPullup()        do { WPUCbits.WPUC0 = 0; } while(0)
#define canTxPin_SetPushPull()        do { ODCONCbits.ODCC0 = 0; } while(0)
#define canTxPin_SetOpenDrain()       do { ODCONCbits.ODCC0 = 1; } while(0)
#define canTxPin_SetAnalogMode()      do { ANSELCbits.ANSELC0 = 1; } while(0)
#define canTxPin_SetDigitalMode()     do { ANSELCbits.ANSELC0 = 0; } while(0)

// get/set RC1 aliases
#define ppm1_TRIS                 TRISCbits.TRISC1
#define ppm1_LAT                  LATCbits.LATC1
#define ppm1_PORT                 PORTCbits.RC1
#define ppm1_WPU                  WPUCbits.WPUC1
#define ppm1_OD                   ODCONCbits.ODCC1
#define ppm1_ANS                  ANSELCbits.ANSELC1
#define ppm1_SetHigh()            do { LATCbits.LATC1 = 1; } while(0)
#define ppm1_SetLow()             do { LATCbits.LATC1 = 0; } while(0)
#define ppm1_Toggle()             do { LATCbits.LATC1 = ~LATCbits.LATC1; } while(0)
#define ppm1_GetValue()           PORTCbits.RC1
#define ppm1_SetDigitalInput()    do { TRISCbits.TRISC1 = 1; } while(0)
#define ppm1_SetDigitalOutput()   do { TRISCbits.TRISC1 = 0; } while(0)
#define ppm1_SetPullup()          do { WPUCbits.WPUC1 = 1; } while(0)
#define ppm1_ResetPullup()        do { WPUCbits.WPUC1 = 0; } while(0)
#define ppm1_SetPushPull()        do { ODCONCbits.ODCC1 = 0; } while(0)
#define ppm1_SetOpenDrain()       do { ODCONCbits.ODCC1 = 1; } while(0)
#define ppm1_SetAnalogMode()      do { ANSELCbits.ANSELC1 = 1; } while(0)
#define ppm1_SetDigitalMode()     do { ANSELCbits.ANSELC1 = 0; } while(0)

// get/set RC2 aliases
#define ppm2_TRIS                 TRISCbits.TRISC2
#define ppm2_LAT                  LATCbits.LATC2
#define ppm2_PORT                 PORTCbits.RC2
#define ppm2_WPU                  WPUCbits.WPUC2
#define ppm2_OD                   ODCONCbits.ODCC2
#define ppm2_ANS                  ANSELCbits.ANSELC2
#define ppm2_SetHigh()            do { LATCbits.LATC2 = 1; } while(0)
#define ppm2_SetLow()             do { LATCbits.LATC2 = 0; } while(0)
#define ppm2_Toggle()             do { LATCbits.LATC2 = ~LATCbits.LATC2; } while(0)
#define ppm2_GetValue()           PORTCbits.RC2
#define ppm2_SetDigitalInput()    do { TRISCbits.TRISC2 = 1; } while(0)
#define ppm2_SetDigitalOutput()   do { TRISCbits.TRISC2 = 0; } while(0)
#define ppm2_SetPullup()          do { WPUCbits.WPUC2 = 1; } while(0)
#define ppm2_ResetPullup()        do { WPUCbits.WPUC2 = 0; } while(0)
#define ppm2_SetPushPull()        do { ODCONCbits.ODCC2 = 0; } while(0)
#define ppm2_SetOpenDrain()       do { ODCONCbits.ODCC2 = 1; } while(0)
#define ppm2_SetAnalogMode()      do { ANSELCbits.ANSELC2 = 1; } while(0)
#define ppm2_SetDigitalMode()     do { ANSELCbits.ANSELC2 = 0; } while(0)

// get/set RC3 aliases
#define ppm3_TRIS                 TRISCbits.TRISC3
#define ppm3_LAT                  LATCbits.LATC3
#define ppm3_PORT                 PORTCbits.RC3
#define ppm3_WPU                  WPUCbits.WPUC3
#define ppm3_OD                   ODCONCbits.ODCC3
#define ppm3_ANS                  ANSELCbits.ANSELC3
#define ppm3_SetHigh()            do { LATCbits.LATC3 = 1; } while(0)
#define ppm3_SetLow()             do { LATCbits.LATC3 = 0; } while(0)
#define ppm3_Toggle()             do { LATCbits.LATC3 = ~LATCbits.LATC3; } while(0)
#define ppm3_GetValue()           PORTCbits.RC3
#define ppm3_SetDigitalInput()    do { TRISCbits.TRISC3 = 1; } while(0)
#define ppm3_SetDigitalOutput()   do { TRISCbits.TRISC3 = 0; } while(0)
#define ppm3_SetPullup()          do { WPUCbits.WPUC3 = 1; } while(0)
#define ppm3_ResetPullup()        do { WPUCbits.WPUC3 = 0; } while(0)
#define ppm3_SetPushPull()        do { ODCONCbits.ODCC3 = 0; } while(0)
#define ppm3_SetOpenDrain()       do { ODCONCbits.ODCC3 = 1; } while(0)
#define ppm3_SetAnalogMode()      do { ANSELCbits.ANSELC3 = 1; } while(0)
#define ppm3_SetDigitalMode()     do { ANSELCbits.ANSELC3 = 0; } while(0)

// get/set RC4 aliases
#define canId1_TRIS                 TRISCbits.TRISC4
#define canId1_LAT                  LATCbits.LATC4
#define canId1_PORT                 PORTCbits.RC4
#define canId1_WPU                  WPUCbits.WPUC4
#define canId1_OD                   ODCONCbits.ODCC4
#define canId1_ANS                  ANSELCbits.ANSELC4
#define canId1_SetHigh()            do { LATCbits.LATC4 = 1; } while(0)
#define canId1_SetLow()             do { LATCbits.LATC4 = 0; } while(0)
#define canId1_Toggle()             do { LATCbits.LATC4 = ~LATCbits.LATC4; } while(0)
#define canId1_GetValue()           PORTCbits.RC4
#define canId1_SetDigitalInput()    do { TRISCbits.TRISC4 = 1; } while(0)
#define canId1_SetDigitalOutput()   do { TRISCbits.TRISC4 = 0; } while(0)
#define canId1_SetPullup()          do { WPUCbits.WPUC4 = 1; } while(0)
#define canId1_ResetPullup()        do { WPUCbits.WPUC4 = 0; } while(0)
#define canId1_SetPushPull()        do { ODCONCbits.ODCC4 = 0; } while(0)
#define canId1_SetOpenDrain()       do { ODCONCbits.ODCC4 = 1; } while(0)
#define canId1_SetAnalogMode()      do { ANSELCbits.ANSELC4 = 1; } while(0)
#define canId1_SetDigitalMode()     do { ANSELCbits.ANSELC4 = 0; } while(0)

// get/set RC5 aliases
#define canId2_TRIS                 TRISCbits.TRISC5
#define canId2_LAT                  LATCbits.LATC5
#define canId2_PORT                 PORTCbits.RC5
#define canId2_WPU                  WPUCbits.WPUC5
#define canId2_OD                   ODCONCbits.ODCC5
#define canId2_ANS                  ANSELCbits.ANSELC5
#define canId2_SetHigh()            do { LATCbits.LATC5 = 1; } while(0)
#define canId2_SetLow()             do { LATCbits.LATC5 = 0; } while(0)
#define canId2_Toggle()             do { LATCbits.LATC5 = ~LATCbits.LATC5; } while(0)
#define canId2_GetValue()           PORTCbits.RC5
#define canId2_SetDigitalInput()    do { TRISCbits.TRISC5 = 1; } while(0)
#define canId2_SetDigitalOutput()   do { TRISCbits.TRISC5 = 0; } while(0)
#define canId2_SetPullup()          do { WPUCbits.WPUC5 = 1; } while(0)
#define canId2_ResetPullup()        do { WPUCbits.WPUC5 = 0; } while(0)
#define canId2_SetPushPull()        do { ODCONCbits.ODCC5 = 0; } while(0)
#define canId2_SetOpenDrain()       do { ODCONCbits.ODCC5 = 1; } while(0)
#define canId2_SetAnalogMode()      do { ANSELCbits.ANSELC5 = 1; } while(0)
#define canId2_SetDigitalMode()     do { ANSELCbits.ANSELC5 = 0; } while(0)

// get/set RC6 aliases
#define canId3_TRIS                 TRISCbits.TRISC6
#define canId3_LAT                  LATCbits.LATC6
#define canId3_PORT                 PORTCbits.RC6
#define canId3_WPU                  WPUCbits.WPUC6
#define canId3_OD                   ODCONCbits.ODCC6
#define canId3_ANS                  ANSELCbits.ANSELC6
#define canId3_SetHigh()            do { LATCbits.LATC6 = 1; } while(0)
#define canId3_SetLow()             do { LATCbits.LATC6 = 0; } while(0)
#define canId3_Toggle()             do { LATCbits.LATC6 = ~LATCbits.LATC6; } while(0)
#define canId3_GetValue()           PORTCbits.RC6
#define canId3_SetDigitalInput()    do { TRISCbits.TRISC6 = 1; } while(0)
#define canId3_SetDigitalOutput()   do { TRISCbits.TRISC6 = 0; } while(0)
#define canId3_SetPullup()          do { WPUCbits.WPUC6 = 1; } while(0)
#define canId3_ResetPullup()        do { WPUCbits.WPUC6 = 0; } while(0)
#define canId3_SetPushPull()        do { ODCONCbits.ODCC6 = 0; } while(0)
#define canId3_SetOpenDrain()       do { ODCONCbits.ODCC6 = 1; } while(0)
#define canId3_SetAnalogMode()      do { ANSELCbits.ANSELC6 = 1; } while(0)
#define canId3_SetDigitalMode()     do { ANSELCbits.ANSELC6 = 0; } while(0)

// get/set RC7 aliases
#define canRxPin_TRIS                 TRISCbits.TRISC7
#define canRxPin_LAT                  LATCbits.LATC7
#define canRxPin_PORT                 PORTCbits.RC7
#define canRxPin_WPU                  WPUCbits.WPUC7
#define canRxPin_OD                   ODCONCbits.ODCC7
#define canRxPin_ANS                  ANSELCbits.ANSELC7
#define canRxPin_SetHigh()            do { LATCbits.LATC7 = 1; } while(0)
#define canRxPin_SetLow()             do { LATCbits.LATC7 = 0; } while(0)
#define canRxPin_Toggle()             do { LATCbits.LATC7 = ~LATCbits.LATC7; } while(0)
#define canRxPin_GetValue()           PORTCbits.RC7
#define canRxPin_SetDigitalInput()    do { TRISCbits.TRISC7 = 1; } while(0)
#define canRxPin_SetDigitalOutput()   do { TRISCbits.TRISC7 = 0; } while(0)
#define canRxPin_SetPullup()          do { WPUCbits.WPUC7 = 1; } while(0)
#define canRxPin_ResetPullup()        do { WPUCbits.WPUC7 = 0; } while(0)
#define canRxPin_SetPushPull()        do { ODCONCbits.ODCC7 = 0; } while(0)
#define canRxPin_SetOpenDrain()       do { ODCONCbits.ODCC7 = 1; } while(0)
#define canRxPin_SetAnalogMode()      do { ANSELCbits.ANSELC7 = 1; } while(0)
#define canRxPin_SetDigitalMode()     do { ANSELCbits.ANSELC7 = 0; } while(0)

/**
 * @ingroup  pinsdriver
 * @brief GPIO and peripheral I/O initialization
 * @param none
 * @return none
 */
void PIN_MANAGER_Initialize (void);

/**
 * @ingroup  pinsdriver
 * @brief Interrupt on Change Handling routine
 * @param none
 * @return none
 */
void PIN_MANAGER_IOC(void);


#endif // PINS_H
/**
 End of File
*/