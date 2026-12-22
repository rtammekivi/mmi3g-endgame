/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestWriteBuffer __asm__("d_09d02cc4");
extern const SDebugArgument argumentRequestWriteBufferNameSpace0 __asm__("d_09d02cb4");
extern const SDebugArgument argumentRequestWriteBufferNameSpace1 __asm__("d_09d02ca4");
extern const SDebugArgument argumentRequestWriteBufferSisId0 __asm__("d_09d02c94");
extern const SDebugArgument argumentRequestWriteBufferSisId1 __asm__("d_09d02c84");
extern const SDebugArgument argumentRequestWriteBufferSisId2 __asm__("d_09d02c74");
extern const SDebugArgument argumentRequestWriteBufferSisId3 __asm__("d_09d02c64");
extern const SDebugArgument argumentRequestWriteBufferText __asm__("d_09d02c54");

int debugRequestWriteBuffer() __asm__("FUN_088f4810");

int debugRequestWriteBuffer()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferSisId0, &sisId0);
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferSisId1, &sisId1);
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferSisId2, &sisId2);
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferSisId3, &sisId3);
    CHBString text;
    readArgument(&commandRequestWriteBuffer, &argumentRequestWriteBufferText, &text);
    CPersistenceData data;
    unsigned size = text.length();
    if (size & 1)
        return 0;
    const char *digits = text.text();
    for (unsigned i = 0; i < size; i += 2) {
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
        data.append(value);
    }
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000002, consumerClient());
        broker->requestWriteBuffer(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), data);
    }
    return 0;
}
