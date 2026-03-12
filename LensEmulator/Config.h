#ifndef Config_h
#define Config_h

/** Print debug information. May introduce latency that affects timing. */
#define DEBUG true

/** Print message timing information. */
#define DEBUG_TIMING true

/**
 * LISTEN_ONLY — snoop on traffic between a real lens and a real camera body.
 * No messages are sent in this mode; both data lines are read-only.
 * Wiring: Serial1 RX (PIN0) = LENS7, Serial2 RX (PIN9) = BODY7.
 *
 * When false, the Teensy emulates a lens:
 * Wiring: Serial1 TX (PIN1) = LENS7, Serial2 RX (PIN9) = BODY7.
 */
#define LISTEN_ONLY false

#endif
