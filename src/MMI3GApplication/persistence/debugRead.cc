/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestReadInt __asm__("d_09d02e48");
extern const SDebugArgument argumentRequestReadIntNameSpace0 __asm__("d_09d02e38");
extern const SDebugArgument argumentRequestReadIntNameSpace1 __asm__("d_09d02e28");
extern const SDebugArgument argumentRequestReadIntSisId0 __asm__("d_09d02e18");
extern const SDebugArgument argumentRequestReadIntSisId1 __asm__("d_09d02e08");
extern const SDebugArgument argumentRequestReadIntSisId2 __asm__("d_09d02df8");
extern const SDebugArgument argumentRequestReadIntSisId3 __asm__("d_09d02de8");

extern const SDebugCommand commandRequestReadBuffer __asm__("d_09d02d40");
extern const SDebugArgument argumentRequestReadBufferNameSpace0 __asm__("d_09d02d30");
extern const SDebugArgument argumentRequestReadBufferNameSpace1 __asm__("d_09d02d20");
extern const SDebugArgument argumentRequestReadBufferSisId0 __asm__("d_09d02d10");
extern const SDebugArgument argumentRequestReadBufferSisId1 __asm__("d_09d02d00");
extern const SDebugArgument argumentRequestReadBufferSisId2 __asm__("d_09d02cf0");
extern const SDebugArgument argumentRequestReadBufferSisId3 __asm__("d_09d02ce0");

extern const SDebugCommand commandRequestReadArray __asm__("d_09d02c38");
extern const SDebugArgument argumentRequestReadArrayNameSpace0 __asm__("d_09d02c28");
extern const SDebugArgument argumentRequestReadArrayNameSpace1 __asm__("d_09d02c18");
extern const SDebugArgument argumentRequestReadArraySisId0 __asm__("d_09d02c08");
extern const SDebugArgument argumentRequestReadArraySisId1 __asm__("d_09d02bf8");
extern const SDebugArgument argumentRequestReadArraySisId2 __asm__("d_09d02be8");
extern const SDebugArgument argumentRequestReadArraySisId3 __asm__("d_09d02bd8");

extern const SDebugCommand commandRequestReadString __asm__("d_09d02b30");
extern const SDebugArgument argumentRequestReadStringNameSpace0 __asm__("d_09d02b20");
extern const SDebugArgument argumentRequestReadStringNameSpace1 __asm__("d_09d02b10");
extern const SDebugArgument argumentRequestReadStringSisId0 __asm__("d_09d02b00");
extern const SDebugArgument argumentRequestReadStringSisId1 __asm__("d_09d02af0");
extern const SDebugArgument argumentRequestReadStringSisId2 __asm__("d_09d02ae0");
extern const SDebugArgument argumentRequestReadStringSisId3 __asm__("d_09d02ad0");

int debugRequestReadInt() __asm__("FUN_088f2d10");
int debugRequestReadBuffer() __asm__("FUN_088f2f44");
int debugRequestReadArray() __asm__("FUN_088f3050");
int debugRequestReadString() __asm__("FUN_088f315c");

int debugRequestReadInt()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestReadInt, &argumentRequestReadIntNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadInt, &argumentRequestReadIntNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadInt, &argumentRequestReadIntSisId0, &sisId0);
    readArgument(&commandRequestReadInt, &argumentRequestReadIntSisId1, &sisId1);
    readArgument(&commandRequestReadInt, &argumentRequestReadIntSisId2, &sisId2);
    readArgument(&commandRequestReadInt, &argumentRequestReadIntSisId3, &sisId3);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000001, consumerClient());
        broker->requestReadInt(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48));
    }
    return 0;
}

int debugRequestReadBuffer()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferSisId0, &sisId0);
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferSisId1, &sisId1);
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferSisId2, &sisId2);
    readArgument(&commandRequestReadBuffer, &argumentRequestReadBufferSisId3, &sisId3);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000003, consumerClient());
        broker->requestReadBuffer(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48));
    }
    return 0;
}

int debugRequestReadArray()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestReadArray, &argumentRequestReadArrayNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadArray, &argumentRequestReadArrayNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadArray, &argumentRequestReadArraySisId0, &sisId0);
    readArgument(&commandRequestReadArray, &argumentRequestReadArraySisId1, &sisId1);
    readArgument(&commandRequestReadArray, &argumentRequestReadArraySisId2, &sisId2);
    readArgument(&commandRequestReadArray, &argumentRequestReadArraySisId3, &sisId3);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000007, consumerClient());
        broker->requestReadArray(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48));
    }
    return 0;
}

int debugRequestReadString()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestReadString, &argumentRequestReadStringNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadString, &argumentRequestReadStringNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadString, &argumentRequestReadStringSisId0, &sisId0);
    readArgument(&commandRequestReadString, &argumentRequestReadStringSisId1, &sisId1);
    readArgument(&commandRequestReadString, &argumentRequestReadStringSisId2, &sisId2);
    readArgument(&commandRequestReadString, &argumentRequestReadStringSisId3, &sisId3);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000005, consumerClient());
        broker->requestReadString(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48));
    }
    return 0;
}
