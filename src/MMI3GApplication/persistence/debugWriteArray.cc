/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestWriteIntSet __asm__("d_09d0299c");
extern const SDebugArgument argumentRequestWriteIntSetNameSpace0 __asm__("d_09d0298c");
extern const SDebugArgument argumentRequestWriteIntSetNameSpace1 __asm__("d_09d0297c");
extern const SDebugArgument argumentRequestWriteIntSetSisId0 __asm__("d_09d0296c");
extern const SDebugArgument argumentRequestWriteIntSetSisId1 __asm__("d_09d0295c");
extern const SDebugArgument argumentRequestWriteIntSetSisId2 __asm__("d_09d0294c");
extern const SDebugArgument argumentRequestWriteIntSetSisId3 __asm__("d_09d0293c");
extern const SDebugArgument argumentRequestWriteIntSetCount __asm__("d_09d0292c");
extern const SDebugArgument argumentRequestWriteIntSetValue0 __asm__("d_09d0291c");
extern const SDebugArgument argumentRequestWriteIntSetValue1 __asm__("d_09d0290c");
extern const SDebugArgument argumentRequestWriteIntSetValue2 __asm__("d_09d028fc");
extern const SDebugArgument argumentRequestWriteIntSetValue3 __asm__("d_09d028ec");

extern const SDebugCommand commandRequestWriteArray __asm__("d_09d02bbc");
extern const SDebugArgument argumentRequestWriteArrayNameSpace0 __asm__("d_09d02bac");
extern const SDebugArgument argumentRequestWriteArrayNameSpace1 __asm__("d_09d02b9c");
extern const SDebugArgument argumentRequestWriteArraySisId0 __asm__("d_09d02b8c");
extern const SDebugArgument argumentRequestWriteArraySisId1 __asm__("d_09d02b7c");
extern const SDebugArgument argumentRequestWriteArraySisId2 __asm__("d_09d02b6c");
extern const SDebugArgument argumentRequestWriteArraySisId3 __asm__("d_09d02b5c");
extern const SDebugArgument argumentRequestWriteArrayText __asm__("d_09d02b4c");

int debugRequestWriteIntSet() __asm__("FUN_088f44c0");
int debugRequestWriteArray() __asm__("FUN_088f4684");

int debugRequestWriteIntSet()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    int count;
    int values[4];
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetSisId0, &sisId0);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetSisId1, &sisId1);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetSisId2, &sisId2);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetSisId3, &sisId3);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetCount, &count);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetValue0, &values[0]);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetValue1, &values[1]);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetValue2, &values[2]);
    readArgument(&commandRequestWriteIntSet, &argumentRequestWriteIntSetValue3, &values[3]);
    CPersistenceIntArray data;
    for (int i = 0; int(i < count && i < 4); i++)
        data.append(values[i]);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000008, consumerClient());
        broker->requestWriteIntSet(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), count, data);
    }
    return 0;
}

int debugRequestWriteArray()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArrayNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArrayNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArraySisId0, &sisId0);
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArraySisId1, &sisId1);
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArraySisId2, &sisId2);
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArraySisId3, &sisId3);
    CHBString text;
    readArgument(&commandRequestWriteArray, &argumentRequestWriteArrayText, &text);
    CPersistenceIntArray data;
    for (unsigned i = 0; i < text.size(); i++)
        data.append(text.at(i));
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000006, consumerClient());
        broker->requestWriteArray(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), data);
    }
    return 0;
}
