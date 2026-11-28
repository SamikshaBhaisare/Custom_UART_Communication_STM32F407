# Custom UART Communication Protocol Using STM32F407

## Project Overview
This project implements a custom UART communication protocol between an STM32F407 Discovery board and a Windows PC using register-level UART configuration.

The PC sends command packets to the STM32 microcontroller. The STM32 receives and validates the packets, then controls the onboard LED and sends ACK/NACK responses.

## Hardware Used
- STM32F407G-DISC1 Discovery Board
- USB-to-TTL Converter (3.3V logic)
- Jumper Wires
- Windows PC

## Communication Configuration
- UART: USART2
- TX: PA2
- RX: PA3
- Baud Rate: 9600
- Frame Format: 8-N-1
- Alternate Function: AF7

## Packet Format

`START | LENGTH | CMD | DATA | CRC8 | END`

| Field | Description |
|---|---|
| START | 0xAA |
| LENGTH | Data length |
| CMD | Command |
| DATA | Command data |
| CRC8 | Error detection |
| END | 0x55 |

CRC-8 uses polynomial 0x07 with initial value 0x00. CRC is calculated over LENGTH, CMD and DATA.

## Supported Commands
- 0x01 – LED ON
- 0x02 – LED OFF
- 0x03 – LED TOGGLE
- 0x04 – GET STATUS

## STM32 Firmware Features
- Register-level USART2 configuration
- UART receive interrupt
- Ring buffer
- Packet parsing using a state machine
- CRC-8 validation
- Packet timeout detection
- ACK/NACK responses
- Onboard LED control

## PC Sender Features
- Windows serial communication using C
- Sends UART command packets
- Receives STM32 responses
- Checks ACK response
- Retries transmission up to 3 attempts if ACK is not received

## Testing Performed
- LED ON command
- LED OFF command
- LED TOGGLE command
- Invalid command handling
- CRC error detection
- Packet timeout handling
- Noise byte handling
- Automatic retry when ACK is not received

## Project Folder Structure

```text
Custom_UART_Communication_STM32F407/
|
|-- Hardware_Photos/
|-- STM32_Firmware/
|-- PC_Sender/
|-- Test_Results/
|
|-- README.md
```

## Learning Outcomes
- UART communication
- STM32 register-level programming
- Interrupt handling
- Ring buffer implementation
- State machine-based packet parsing
- CRC error detection
- PC-to-microcontroller communication
- Basic error handling and retry mechanism

## Note
This project was developed and tested using an STM32F407 Discovery board and a USB-to-TTL converter. The test results and hardware photographs are included in their respective folders.