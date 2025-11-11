#include <stdio.h>     // Standard I/O functions (printf, etc.)
#include <fcntl.h>     // For file control options like open()
#include <termios.h>   // For configuring serial port settings
#include <unistd.h>    // For read(), write(), close(), and other POSIX functions

#define PORT "/dev/ttyUSB0"
#define BAUD_RATE B115200

int main() {
    // Open the serial port device at /dev/ttyUSB0
    // O_RDONLY = open for reading only
    // O_NOCTTY = don’t make this port the controlling terminal for the process
    int serial_port = open(PORT, O_RDONLY | O_NOCTTY);

    // Declare a struct to store serial port configuration
    struct termios tty;

    // Get the current serial port settings into 'tty'
    tcgetattr(serial_port, &tty);

    // Set the input baud rate to 115200 (must match the microcontroller's setting)
    cfsetispeed(&tty, BAUD_RATE);

    // Set the output baud rate to 115200 as well
    cfsetospeed(&tty, BAUD_RATE);

    // Enable the receiver and set local mode (ignore modem control lines)
    tty.c_cflag |= (CLOCAL | CREAD);

    // Apply the modified settings to the serial port immediately
    tcsetattr(serial_port, TCSANOW, &tty);

    // Create a buffer to store incoming data
    char buffer[256];

    // Infinite loop to continuously read data from the serial port
    while (1) {
        // Read up to sizeof(buffer) bytes from the serial port
        int n = read(serial_port, buffer, sizeof(buffer));

        // If some bytes were actually read
        if (n > 0) {
            // Null-terminate the string so printf knows where to stop
            buffer[n] = '\0';

            // Print the received data to stdout
            printf("%s", buffer);

            // (TODO) Later you can parse the data or log it to a file
        }
    }

    // Close the serial port when done (though this line will never be reached here)
    close(serial_port);

    return 0;
}

