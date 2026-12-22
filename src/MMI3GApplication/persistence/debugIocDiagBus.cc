/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN12CDiagBusDataC1Ei=0x0807dc60 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestIocDiagBus __asm__("d_09d0275c");
extern const SDebugArgument argumentRequestIocDiagBusKey0 __asm__("d_09d0274c");
extern const SDebugArgument argumentRequestIocDiagBusKey1 __asm__("d_09d0273c");
extern const SDebugArgument argumentRequestIocDiagBusText __asm__("d_09d0272c");
extern CIOCDiagBusBroker *diagBusBroker __asm__("d_09a5031c");

int debugRequestIocDiagBus() __asm__("FUN_088f3644");

static inline CSPHIOCDiagBusClient *diagBusClient()
{
    if (!consumer)
        return 0;
    return consumer;
}

int debugRequestIocDiagBus()
{
    int key0 = 0;
    int key1 = 0;
    readArgument(&commandRequestIocDiagBus, &argumentRequestIocDiagBusKey0, &key0);
    readArgument(&commandRequestIocDiagBus, &argumentRequestIocDiagBusKey1, &key1);
    CHBString text;
    readArgument(&commandRequestIocDiagBus, &argumentRequestIocDiagBusText, &text);
    CDiagBusData data(text.size());
    unsigned char bytes[128];
    unsigned size = text.length();
    const char *digits = text.text();
    for (unsigned i = 0; i < size / 2 * 2; i += 2) {
        unsigned char value;
        char high = digits[i];
        if (high >= '0' && high <= '9')
            value = (high - '0') << 4;
        else if (high >= 'a' && high <= 'f')
            value = (high - 'a' + 10) << 4;
        else if (high >= 'A' && high <= 'F')
            value = (high - 'A' + 10) << 4;
        else
            return 0;
        char low = digits[i + 1];
        if (low >= '0' && low <= '9')
            value = value + (unsigned char)(low - '0');
        else if (low >= 'a' && low <= 'f')
            value = value + (unsigned char)(low - 'a' + 10);
        else if (low >= 'A' && low <= 'F')
            value = value + (unsigned char)(low - 'A' + 10);
        else
            return 0;
        bytes[i / 2] = value;
    }
    data.stream().write(bytes, size / 2);
    if (connect()) {
        CIOCDiagBusBroker *const &current = diagBusBroker;
        current->request(0x80000000, diagBusClient());
        diagBusBroker->requestIocDiagBus(key0 + (key1 << 16), data);
    }
    return 0;
}
