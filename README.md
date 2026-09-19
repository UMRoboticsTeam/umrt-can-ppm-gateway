# UMRT CAN-to-PPM Gateway

## 1. What the Program Does

This firmware lets you control two servos over a CAN bus. A PIC18F25K83 receives a command addressed to the gateway, reads the servo index and requested position, and updates the control pulse for that servo.

The gateway uses Classic CAN at **500 kbit/s**, **29-bit extended identifiers**, and **eight-byte payloads**. Three DIP switches select its address. Each servo has its own signal output, with a pulse width of **1000-2000 microseconds** repeated approximately every **20 milliseconds**. Both outputs start at **1500 microseconds**, the configured center position, and continue generating their most recently commanded pulse widths.

The MPLAB X project uses the XC8 compiler and can be programmed with an MPLAB Snap. The [hardware branch](https://github.com/UMRoboticsTeam/umrt-can-ppm-gateway/tree/hardware) contains the PCB and schematic.

There are no comments in the code itself. If you are digging deeper into the code or something does not make sense ask one of our good AI friends whom I also used to create and polish this README, which also means take things written here with a grain of salt.

## 2. Firmware Files

| File | Purpose |
| --- | --- |
| [`main.c`](firmware/can-ppm-gateway.X/main.c) | Starts the board, reads the gateway address, initializes CAN and the servo outputs, and repeatedly receives and parses commands. Passes each valid command to the selected servo. Its interrupt handler calls the servo timing routine when Timer1 expires. |
| [`src/board.c`](firmware/can-ppm-gateway.X/src/board.c) | Sets the internal oscillator to 64 MHz, configures digital inputs and outputs, enables the DIP input pull-ups, assigns the CAN pins, and reads the three address switches. |
| [`src/board.h`](firmware/can-ppm-gateway.X/src/board.h) | Declares the board initialization and address-reading functions used by `main.c`. |
| [`src/board_config.h`](firmware/can-ppm-gateway.X/src/board_config.h) | Holds the shared settings: clock frequency, CAN timing, destination range, servo channel count, pulse widths, frame period, and raw-position limits. |
| [`src/can_pic18f25k83.c`](firmware/can-ppm-gateway.X/src/can_pic18f25k83.c) | Configures the PIC's ECAN controller and address filters. Reads received frames from the hardware buffers and converts their identifiers and payloads into a form the program can use. |
| [`src/can_pic18f25k83.h`](firmware/can-ppm-gateway.X/src/can_pic18f25k83.h) | Defines `can_frame_t`, which carries a frame's identifier, extended-frame flag, length, and eight data bytes. Declares the CAN initialization and receive functions. |
| [`src/protocol.c`](firmware/can-ppm-gateway.X/src/protocol.c) | Checks the frame format, identifier, payload length, servo index, and position range. Decodes the position bytes and returns a servo command when all checks pass. Also converts address-switch bits into a destination address. |
| [`src/protocol.h`](firmware/can-ppm-gateway.X/src/protocol.h) | Defines `gateway_servo_command_t`, the parser result codes, and the declarations for parsing commands and matching addresses. |
| [`src/servo.c`](firmware/can-ppm-gateway.X/src/servo.c) | Converts a requested position into a pulse width, stores each channel's setting, and uses Timer1 interrupts to generate the servo signals. |
| [`src/servo.h`](firmware/can-ppm-gateway.X/src/servo.h) | Declares the functions that initialize and start the outputs, set a servo position, and handle Timer1 events. |

The project also includes MCC-generated support files. In particular, [`mcc_generated_files/system/src/config_bits.c`](firmware/can-ppm-gateway.X/mcc_generated_files/system/src/config_bits.c) supplies the device configuration bits, including startup clock and reset settings. Runtime initialization for the application follows the calls in `main.c`.

## 3. CAN Message Format

A command identifies **which gateway** should receive it in the CAN identifier, then identifies **which servo** and **what position** in the payload. Each command updates one servo.

### Identifier: Which Gateway?

The extended 29-bit identifier uses J1939-style fields:

```text
Field:    Priority | R | DP |    PF    |    PS    |  Source
Bits:       28:26  |25 | 24 |   23:16  |   15:8   |   7:0
Example:     011   | 0 |  0 | 11101111 | 01101000 | 00000001
```

Together, the example fields form **`0x0CEF6801`**:

| Field | Example | Meaning |
| --- | --- | --- |
| Priority | `3` | CAN arbitration priority. The gateway accepts any priority value. |
| R | `0` | Reserved bit; must be zero for this command format. |
| DP | `0` | Data page; must be zero for this command format. |
| PF | `0xEF` | PDU Format field used for the servo-control commands. |
| PS | `0x68` | Destination address. Must match the address selected by the gateway's DIP switches. |
| Source | `0x01` | Sender's address. The gateway accepts any source address. |

For this example, the ID can also be read in hexadecimal groups:

```text
0C          EF          68          01
priority    command     gateway     sender
+ R + DP    format      address     address
```

### DIP Switches: Gateway Address

The three address switches are read at startup. Set them before powering on, or reset the PIC after changing them. An ON switch connects its input to ground.

| Address switch | PIC input | Value added to `0x68` when ON |
| --- | --- | ---: |
| 1 (`CAN_ID1`) | RC6 | 1 |
| 2 (`CAN_ID2`) | RC5 | 2 |
| 3 (`CAN_ID3`) | RC4 | 4 |

| Switch 1 | Switch 2 | Switch 3 | Destination | Example CAN ID |
| --- | --- | --- | --- | --- |
| OFF | OFF | OFF | `0x68` | `0x0CEF6801` |
| ON | OFF | OFF | `0x69` | `0x0CEF6901` |
| OFF | ON | OFF | `0x6A` | `0x0CEF6A01` |
| ON | ON | OFF | `0x6B` | `0x0CEF6B01` |
| OFF | OFF | ON | `0x6C` | `0x0CEF6C01` |
| ON | OFF | ON | `0x6D` | `0x0CEF6D01` |
| OFF | ON | ON | `0x6E` | `0x0CEF6E01` |
| ON | ON | ON | `0x6F` | `0x0CEF6F01` |

Circuit 4 of the DIP switch controls the PCB's CAN termination resistor. Circuits 1-3 select the address.

### Payload: Which Servo and Position?

The payload is exactly **eight bytes**. The CAN data length code (DLC) must be `8`.

```text
Byte:      0       1       2       3       4       5       6       7
Example:  00      00      7D      00      00      00      00      00
          |       |_______|      |_______________|       |       |
        Servo     Position           Reserved         Message Reserved
        index     low, high                            counter
```

| Byte(s) | Label | Meaning |
| --- | --- | --- |
| 0 | Servo index | `0` selects Servo 0 on RC1; `1` selects Servo 1 on RC2. Other indices are rejected. |
| 1-2 | Requested position | Unsigned 16-bit value in little-endian order: low byte first, high byte second. Represents a percentage of the configured servo range. |
| 3-5 | Reserved | Ignored by the gateway. Use `00` in these bytes. |
| 6 | Message counter | Copied into the decoded command. Any byte value is accepted; servo positioning uses the index and requested position. |
| 7 | Reserved | Ignored by the gateway. Use `00` in this byte. |

Decode the requested position as:

```text
raw_position = byte_1 + (byte_2 * 256)
position_percent = raw_position / 640

Example: bytes 00 7D
raw_position = 0x7D00 = 32000
position_percent = 32000 / 640 = 50%
```

The parser accepts raw values from `0` through `64255`. The servo conversion limits values above `64000` to the maximum configured pulse width. Values above `64255` are rejected.

| Position | Raw value | Bytes 1-2 | Nominal pulse width |
| --- | ---: | --- | ---: |
| Minimum, 0% | 0 | `00 00` | 1000 us |
| 25% | 16000 | `80 3E` | 1250 us |
| Center, 50% | 32000 | `00 7D` | 1500 us |
| 75% | 48000 | `80 BB` | 1750 us |
| Maximum, 100% | 64000 | `00 FA` | 2000 us |

The percentage refers to the configured pulse range. The physical angle reached depends on the servo and its calibration.

### Complete Example

With all three address switches OFF, this command centers Servo 0:

```sh
cansend can0 0CEF6801#00007D0000000000
```

```text
CAN ID       Payload
0CEF6801  #  00 | 00 7D | 00 00 00 | 00 | 00
     |        |     |         |        |    |
gateway     servo  50%     reserved  counter reserved
  0x68        0
```

To center Servo 1 on the same gateway, change the first payload byte to `01`:

```sh
cansend can0 0CEF6801#01007D0000000000
```

These examples assume `can0` is already configured for Classic CAN at 500 kbit/s. The eight-digit identifier selects an extended frame in `cansend`.

## 4. Message Flow

At startup, the PIC reads the DIP address, loads the CAN filters, and starts both servo outputs at the center pulse width. During operation, the main loop processes received messages while Timer1 interrupts keep generating the output pulses.

```mermaid
flowchart TD
    subgraph Reception["CAN reception and command processing"]
        A["CAN message arrives through the transceiver"] --> B{"ECAN identifier filter accepts it?"}
        B -->|No| X["Discard frame; existing servo settings continue"]
        B -->|Yes| C["CAN controller stores the frame in a receive buffer"]
        C --> D["main.c polls can_receive() and reads the frame"]
        D --> E{"Extended frame, matching ID fields, and DLC = 8?"}
        E -->|No| X
        E -->|Yes| F["protocol.c decodes servo index and little-endian position"]
        F --> G{"Servo index is 0 or 1, and raw position is at most 64255?"}
        G -->|No| X
        G -->|Yes| H["main.c calls servo_set_angle_raw() for the selected servo"]
        H --> I["servo.c limits raw position to 64000 and converts it to pulse duration"]
        I --> J["Update the selected channel's stored duration"]
        J --> K["Return to checking for another CAN frame"]
        X --> K
    end

    subgraph Signals["Continuous servo output using Timer1 interrupts"]
        P["Stored pulse durations for Servo 0 and Servo 1"] -.-> T0
        P -.-> T1
        T0["Drive RC1 high for Servo 0's stored duration"] --> T1["Drive RC1 low; drive RC2 high for Servo 1's stored duration"]
        T1 --> T2["Drive RC2 low and wait for the remaining frame interval"]
        T2 -->|Repeat about every 20 ms| T0
        T0 -.-> S0["Servo 0 receives its control pulse"]
        T1 -.-> S1["Servo 1 receives its control pulse"]
    end

    J -.->|Selected channel only| P
```

Each accepted command changes one stored pulse duration. The other servo keeps its current setting, and Timer1 continues producing both signals while the program checks for the next CAN message.
