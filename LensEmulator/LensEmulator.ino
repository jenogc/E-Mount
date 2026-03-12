#include "Config.h"
#include "../lib/Constants.h"
#include "../lib/DebugTools.h"
#include "../lib/Message.h"
#include "../lib/Message05.h"

Message05 *message05 = new Message05(MESSAGE_CLASS_NORMAL, 0, 0x05, norm05, sizeof(norm05));
Message   *message06 = new Message  (MESSAGE_CLASS_NORMAL, 0, 0x06, norm06, sizeof(norm06));

int  bodyToLensBufferPosition = INVALID_POSITION;
int  lensToBodyBufferPosition = INVALID_POSITION;
int  packetLength             = INVALID_POSITION;
byte bodyToLensBuffer[INPUT_BUFFER_SIZE] = {0};
byte lensToBodyBuffer[INPUT_BUFFER_SIZE] = {0};

byte    inited             = LISTEN_ONLY ? INIT_COMPLETE : 0;
int     unusedClockWindows = 0;
boolean highspeedMode      = false;

void startMessage() {
    while (digitalRead(PIN_BODY_CS_LENS)) { delayMicroseconds(1); }
    digitalWrite(PIN_LENS_CS_BODY, HIGH);
    printLenCS(true);
    delayMicroseconds(40);
}

void finishMessage() {
    Serial1.flush();
    delayMicroseconds(40);
    digitalWrite(PIN_LENS_CS_BODY, LOW);
    printLenCS(false);
    unusedClockWindows = 0;
}

void printLenCS(bool val) {
    if (inited < INIT_COMPLETE || DEBUG_TIMING) {
        Serial.print(val ? "[L:" : "[l:");
        Serial.print(micros());
        Serial.println("]");
    }
}

void setLowspeedMode() {
    if (!highspeedMode) return;
    Serial1.setRX(PIN_SERIAL1_RX);
    Serial1.setTX(LISTEN_ONLY ? PIN_SERIAL1_TX_LISTEN : PIN_SERIAL1_TX_ACTIVE);
    Serial1.begin(750000, SERIAL_8N1);
    Serial2.setRX(PIN_SERIAL2_RX);
    Serial2.begin(750000, SERIAL_8N1);
    highspeedMode = false;
}

void setHighspeedMode() {
    if (highspeedMode) return;
    Serial1.setRX(PIN_SERIAL1_RX);
    Serial1.setTX(LISTEN_ONLY ? PIN_SERIAL1_TX_LISTEN : PIN_SERIAL1_TX_ACTIVE);
    Serial1.begin(1500000, SERIAL_8N1);
    Serial2.setRX(PIN_SERIAL2_RX);
    Serial2.begin(1500000, SERIAL_8N1);
    highspeedMode = true;
}

void bodyVdChange() {
    if (DEBUG_TIMING) {
        Serial.print(digitalRead(PIN_BODY_VD_LENS) ? "C " : "c ");
        Serial.println(micros());
    }
    if (inited != 0) {
        unusedClockWindows++;
        if (unusedClockWindows > 100) {
            Serial.println(RESETTING);
            unusedClockWindows       = 0;
            lensToBodyBufferPosition = INVALID_POSITION;
            bodyToLensBufferPosition = INVALID_POSITION;
            setLowspeedMode();
            if (!LISTEN_ONLY) inited = 0;
        }
    }
}

void lenCsChange() { printLenCS(digitalRead(PIN_LENS_CS_BODY)); }

void bodyCsChange() {
    if (inited < INIT_COMPLETE || DEBUG_TIMING) {
        Serial.print(digitalRead(PIN_BODY_CS_LENS) ? "[B:" : "[b:");
        Serial.print(micros());
        Serial.println("]");
    }
    if (inited == 0) {
        delayMicroseconds(990);
        digitalWrite(PIN_LENS_CS_BODY, HIGH);
        printLenCS(true);
        inited++;
    } else if (inited == 1) {
        delayMicroseconds(305);
        digitalWrite(PIN_LENS_CS_BODY, LOW);
        printLenCS(false);
        Serial.println(INIT_COMPLETE_MSG);
        inited++;
    }
}

void processMessage(Message *input) {
    if (LISTEN_ONLY) {
        unusedClockWindows = 0;
        if (input->messageType == 0x0C) setHighspeedMode();
        return;
    }
    switch (input->messageType) {
        case 0x03: message05->updateBasedOn03(input); break;
        case 0x04:
            startMessage();
            message05->sequenceNumber = input->sequenceNumber + 1;
            message05->setAperture(message05->aperture + 1);
            message05->prepForSending();
            writeSerialDebugable(Serial1, message05->outputBuffer, message05->wireLength);
            finishMessage();
            flushDebugOutputBuffer("Us->Body ");
            delayMicroseconds(10);
            startMessage();
            message06->sequenceNumber = input->sequenceNumber + 1;
            message06->prepForSending();
            writeSerialDebugable(Serial1, message06->outputBuffer, message06->wireLength);
            finishMessage();
            break;
        case 0x01: startMessage(); writeSerialDebugable(Serial1, init01, sizeof(init01)); finishMessage(); break;
        case 0x07: startMessage(); writeSerialDebugable(Serial1, init07, sizeof(init07)); finishMessage(); break;
        case 0x08: startMessage(); writeSerialDebugable(Serial1, init08, sizeof(init08)); finishMessage(); break;
        case 0x09: startMessage(); writeSerialDebugable(Serial1, init09, sizeof(init09)); finishMessage(); break;
        case 0x0A: startMessage(); writeSerialDebugable(Serial1, init0A, sizeof(init0A)); finishMessage(); break;
        case 0x0B: startMessage(); writeSerialDebugable(Serial1, init0B, sizeof(init0B)); finishMessage(); break;
        case 0x0D: startMessage(); writeSerialDebugable(Serial1, init0D, sizeof(init0D)); finishMessage(); break;
        case 0x10: startMessage(); writeSerialDebugable(Serial1, init10, sizeof(init10)); finishMessage(); break;
        case 0x0C: // fall-through: TODO send highspeed confirmation before switching
        case 0x0E:
            startMessage();
            writeSerialDebugable(Serial1, init0D, sizeof(init0D));
            finishMessage();
            break;
    }
}

void processByte(int read, byte *buffer, int &position, int direction) {
    if (position == INVALID_POSITION) {
        if (read == START_BYTE) position = 0;
        else return;
    }
    buffer[position] = read;
    position++;
    if (position >= INPUT_BUFFER_SIZE) { position = INVALID_POSITION; return; }
    if (position == 3) packetLength = (buffer[2] << 8) + buffer[1];
    if (packetLength == position) {
        if (read == END_BYTE) {
            Message *message = new Message(buffer, position);
            processMessage(message);
            delete message;
            Serial.print(direction == lensToBody ? LENS_TO_BODY : BODY_TO_LENS);
            printHexBuffer(buffer, position);
            Serial.print(' ');
            Serial.println(micros());
            if (!LISTEN_ONLY) flushDebugOutputBuffer("Us->Body ");
        }
        position = INVALID_POSITION;
    }
}

void setup() {
    Serial.begin(115200);
    Serial1.setRX(PIN_SERIAL1_RX);
    Serial1.setTX(LISTEN_ONLY ? PIN_SERIAL1_TX_LISTEN : PIN_SERIAL1_TX_ACTIVE);
    Serial1.begin(750000, SERIAL_8N1);
    Serial2.setRX(PIN_SERIAL2_RX);
    Serial2.begin(750000, SERIAL_8N1);
    if (LISTEN_ONLY) {
        pinMode(PIN_LENS_CS_BODY, INPUT);
        attachInterrupt(digitalPinToInterrupt(PIN_LENS_CS_BODY), lenCsChange, CHANGE);
    } else {
        pinMode(PIN_LENS_CS_BODY, OUTPUT);
        digitalWrite(PIN_LENS_CS_BODY, LOW);
    }
    pinMode(PIN_BODY_CS_LENS, INPUT);
    attachInterrupt(digitalPinToInterrupt(PIN_BODY_CS_LENS), bodyCsChange, CHANGE);
    pinMode(PIN_BODY_VD_LENS, INPUT);
    attachInterrupt(digitalPinToInterrupt(PIN_BODY_VD_LENS), bodyVdChange, CHANGE);
}

void loop() {
    if (LISTEN_ONLY && Serial1.available() > 0)
        processByte(Serial1.read(), lensToBodyBuffer, lensToBodyBufferPosition, lensToBody);
    if (Serial2.available() > 0)
        processByte(Serial2.read(), bodyToLensBuffer, bodyToLensBufferPosition, bodyToLens);
}
