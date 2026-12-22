/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestWriteInt __asm__("d_09d02dcc");
extern const SDebugArgument argumentRequestWriteIntNameSpace0 __asm__("d_09d02dbc");
extern const SDebugArgument argumentRequestWriteIntNameSpace1 __asm__("d_09d02dac");
extern const SDebugArgument argumentRequestWriteIntSisId0 __asm__("d_09d02d9c");
extern const SDebugArgument argumentRequestWriteIntSisId1 __asm__("d_09d02d8c");
extern const SDebugArgument argumentRequestWriteIntSisId2 __asm__("d_09d02d7c");
extern const SDebugArgument argumentRequestWriteIntSisId3 __asm__("d_09d02d6c");
extern const SDebugArgument argumentRequestWriteIntValue __asm__("d_09d02d5c");

extern const SDebugCommand commandRequestWriteString __asm__("d_09d02ab4");
extern const SDebugArgument argumentRequestWriteStringNameSpace0 __asm__("d_09d02aa4");
extern const SDebugArgument argumentRequestWriteStringNameSpace1 __asm__("d_09d02a94");
extern const SDebugArgument argumentRequestWriteStringSisId0 __asm__("d_09d02a84");
extern const SDebugArgument argumentRequestWriteStringSisId1 __asm__("d_09d02a74");
extern const SDebugArgument argumentRequestWriteStringSisId2 __asm__("d_09d02a64");
extern const SDebugArgument argumentRequestWriteStringSisId3 __asm__("d_09d02a54");
extern const SDebugArgument argumentRequestWriteStringText __asm__("d_09d02a44");

int debugRequestWriteInt() __asm__("FUN_088f2e1c");
int debugRequestWriteString() __asm__("FUN_088f3268");

int debugRequestWriteInt()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntSisId0, &sisId0);
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntSisId1, &sisId1);
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntSisId2, &sisId2);
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntSisId3, &sisId3);
    int value = 0;
    readArgument(&commandRequestWriteInt, &argumentRequestWriteIntValue, &value);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000000, consumerClient());
        broker->requestWriteInt(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), value);
    }
    return 0;
}

int debugRequestWriteString()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringSisId0, &sisId0);
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringSisId1, &sisId1);
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringSisId2, &sisId2);
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringSisId3, &sisId3);
    CHBString text;
    readArgument(&commandRequestWriteString, &argumentRequestWriteStringText, &text);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000004, consumerClient());
        broker->requestWriteString(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), text);
    }
    return 0;
}
