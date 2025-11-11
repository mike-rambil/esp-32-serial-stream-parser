# ESP32 Serial Stream Parser

A lightweight C program for reading and displaying serial data from ESP32 microcontrollers (or other serial devices) on Linux systems.


## Requirements

- Linux-based operating system
- GCC compiler
- USB-to-serial adapter or ESP32 with USB connection
- Appropriate permissions to access serial ports


## Usage

1. Connect your ESP32 or serial device to your computer via USB
2. Verify the device path (default is `/dev/ttyUSB0`)
3. Compile and Run the program:

```bash
./serial-reader
```

The program will continuously display data received from the serial port.

