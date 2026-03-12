#ifndef DebugTools_h
#define DebugTools_h

byte debugOutputBuffer[INPUT_BUFFER_SIZE] = {0};
int  debugOutputBufferPosition = 0;

void printHexBuffer(byte* buffer, int length) {
    char tmp[3];
    for (int i = 0; i < length; i++) {
        sprintf(tmp, "%.2X", buffer[i]);
        Serial.print(tmp);
    }
}

// Write a single byte to the given port, buffering it for debug output.
void writeSerialDebugable(HardwareSerial &port, byte b) {
    port.write(b);
    if (DEBUG && debugOutputBufferPosition < INPUT_BUFFER_SIZE) {
        debugOutputBuffer[debugOutputBufferPosition++] = b;
    }
}

// Write a buffer to the given port, buffering it for debug output.
void writeSerialDebugable(HardwareSerial &port, byte* buffer, int size) {
    port.write(buffer, size);
    if (DEBUG) {
        int space = INPUT_BUFFER_SIZE - debugOutputBufferPosition;
        memcpy(&debugOutputBuffer[debugOutputBufferPosition], buffer, min(size, space));
        debugOutputBufferPosition += min(size, space);
    }
}

void writeSerialDebugable(HardwareSerial &port, const byte* buffer, int size) {
    writeSerialDebugable(port, (byte*)buffer, size);
}

// Print and clear the accumulated debug output buffer.
void flushDebugOutputBuffer(const String& label) {
    if (DEBUG) {
        Serial.print(label);
        if (debugOutputBufferPosition > 0) {
            printHexBuffer(debugOutputBuffer, debugOutputBufferPosition);
        } else {
            Serial.print("no message");
        }
        debugOutputBufferPosition = 0;
        Serial.println();
    }
}

#endif
