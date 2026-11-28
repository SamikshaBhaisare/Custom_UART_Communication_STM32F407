
#include <stdio.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>

int main()
{
    HANDLE hSerial;
    DCB dcbSerialParams = {0};
    COMMTIMEOUTS timeouts = {0};

    hSerial = CreateFile(
        "\\\\.\\COM8",
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (hSerial == INVALID_HANDLE_VALUE)
    {
        printf("Error opening COM8\n");
        return 1;
    }
dcbSerialParams.DCBlength = sizeof(dcbSerialParams);

if (!GetCommState(hSerial, &dcbSerialParams))
{
    printf("Error getting COM settings\n");
    CloseHandle(hSerial);
    return 1;
}

dcbSerialParams.BaudRate = CBR_9600;
dcbSerialParams.ByteSize = 8;
dcbSerialParams.StopBits = ONESTOPBIT;
dcbSerialParams.Parity = NOPARITY;

if (!SetCommState(hSerial, &dcbSerialParams))
{
    printf("Error setting COM settings\n");
    CloseHandle(hSerial);
    return 1;
}

printf("UART configured: 9600, 8-N-1\n");
// Configure read timeout
timeouts.ReadIntervalTimeout = 50;
timeouts.ReadTotalTimeoutMultiplier = 0;
timeouts.ReadTotalTimeoutConstant = 1000;

if (!SetCommTimeouts(hSerial, &timeouts))
{
    printf("Error setting timeouts\n");
    CloseHandle(hSerial);
    return 1;
}

// Clear old received data
PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
uint8_t packet[] = {
    0xAA, 0x01, 0x01,
    0x01, 0x79, 0x55
};
int attempt;
int ackReceived = 0;

for (attempt = 1; attempt <= 3; attempt++)
{
    DWORD bytesWritten;
    DWORD bytesRead;
    char rxBuffer[100] = {0};

    printf("\nAttempt %d\n", attempt);

    // Send packet
    if (!WriteFile(hSerial, packet, sizeof(packet),
                   &bytesWritten, NULL))
    {
        printf("Packet transmission failed\n");
        continue;
    }

    printf("Bytes sent: %lu\n", (unsigned long)bytesWritten);

    // Receive ACK
    if (ReadFile(hSerial, rxBuffer, sizeof(rxBuffer) - 1,
                 &bytesRead, NULL))
    {
        rxBuffer[bytesRead] = '\0';

        if (strstr(rxBuffer, "ACK: LED ON") != NULL)
        {
            printf("ACK received successfully!\n");
            ackReceived = 1;
            break;
        }
    }

    printf("ACK not received. Retrying...\n");
}

if (ackReceived == 0)
{
    printf("\nERROR: Maximum retry attempts reached!\n");
}
CloseHandle(hSerial);
    return 0;
}
