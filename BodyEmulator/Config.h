#ifndef Config_h
#define Config_h

/** Print debug information. May introduce latency that affects timing. */
#define DEBUG true

/** Print message timing information. */
#define DEBUG_TIMING true

/**
 * VD clock frequency in Hz. A real NEX-7 runs at ~60 Hz.
 * Each VD cycle opens one communication window with the lens.
 */
#define VD_FREQUENCY_HZ 60

/**
 * Sequence number of the first normal-mode message sent to the lens.
 * Incremented with each outgoing normal message.
 */
#define INITIAL_SEQUENCE_NUMBER 1

#endif
