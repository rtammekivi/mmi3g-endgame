#ifndef DIAGLOG_H
#define DIAGLOG_H

class CDiagDataBlocks;
class CDiagMessage;

enum EDiagEvent {
    DIAG_EVENT_EXTERN_IN = 0,
    DIAG_EVENT_EXTERN_OUT = 1,
    DIAG_EVENT_SYSTEM_IN = 2,
    DIAG_EVENT_SYSTEM_OUT = 3,
    DIAG_EVENT_NEXT_LAYER_PASS = 4,
    DIAG_EVENT_NEXT_LAYER_RESULT = 5,
    DIAG_EVENT_NEXT_LAYER_DENIAL = 6,
    DIAG_EVENT_SERVICE_EXEC = 7,
    DIAG_EVENT_SERVICE_RESPONSE = 8,
    DIAG_EVENT_SERVICE_DENIAL = 9,
    DIAG_EVENT_DEBUG_TIME_INFO = 10,
    DIAG_EVENT_DBUS_REQUEST_IN = 50,
    DIAG_EVENT_DBUS_REQUEST_OUT = 51,
    DIAG_EVENT_DBUS_RESPONSE_IN = 52,
    DIAG_EVENT_DBUS_RESPONSE_OUT = 53,
    DIAG_EVENT_EXTERN_DEVICE = 100
};

enum EDiagLogOutput {
    DIAG_LOG_OFF = 0,
    DIAG_LOG_CONSOLE = 1,
    DIAG_LOG_FILE = 2,
    DIAG_LOG_LAST_DIRECT = 9,
    DIAG_LOG_FROZEN = 11
};

enum {
    DIAG_PERFORMANCE_ON = 1,
    DIAG_PERFORMANCE_MEMORY = 2
};

void diagLogMessage(const char *text, const CDiagMessage *message) __asm__("FUN_08fd43dc");
void diagLogBlocks(const char *text, const CDiagDataBlocks *blocks, int value) __asm__("FUN_08fd44e0");
void diagLogBytes(const char *text, int size, const unsigned char *data, int value) __asm__("FUN_08fd4548");
void diagLog(const char *text) __asm__("FUN_08fd46fc");
void diagPrint(const char *format, ...) __asm__("FUN_08fd4bd4");
void diagUpdateLevels() __asm__("FUN_08fd50f8");
void diagFlush(const char *text) __asm__("FUN_08fd51c8");
void diagPrintTime() __asm__("FUN_08fd5254");
void diagRecord(unsigned char event, int info, int restart) __asm__("FUN_08fd530c");
const char *diagEventName(int event) __asm__("FUN_08fd53c8");
void diagPrintRecords() __asm__("FUN_08fd54ac");

#endif
