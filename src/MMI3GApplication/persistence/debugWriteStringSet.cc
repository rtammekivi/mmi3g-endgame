/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 _ZN23CPersistenceStringArrayC1Ev=0x080642b0 _ZN23CPersistenceStringArrayD1Ev=0x0804d4b0 */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestWriteStringSet __asm__("d_09d02844");
extern const SDebugArgument argumentRequestWriteStringSetNameSpace0 __asm__("d_09d02834");
extern const SDebugArgument argumentRequestWriteStringSetNameSpace1 __asm__("d_09d02824");
extern const SDebugArgument argumentRequestWriteStringSetSisId0 __asm__("d_09d02814");
extern const SDebugArgument argumentRequestWriteStringSetSisId1 __asm__("d_09d02804");
extern const SDebugArgument argumentRequestWriteStringSetSisId2 __asm__("d_09d027f4");
extern const SDebugArgument argumentRequestWriteStringSetSisId3 __asm__("d_09d027e4");
extern const SDebugArgument argumentRequestWriteStringSetCount __asm__("d_09d027d4");
extern const SDebugArgument argumentRequestWriteStringSetValue0 __asm__("d_09d027c4");
extern const SDebugArgument argumentRequestWriteStringSetValue1 __asm__("d_09d027b4");
extern const SDebugArgument argumentRequestWriteStringSetValue2 __asm__("d_09d027a4");
extern const SDebugArgument argumentRequestWriteStringSetValue3 __asm__("d_09d02794");

int debugRequestWriteStringSet() __asm__("FUN_088f4c90");

int debugRequestWriteStringSet()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    int count;
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetNameSpace0, &nameSpace0);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetNameSpace1, &nameSpace1);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetSisId0, &sisId0);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetSisId1, &sisId1);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetSisId2, &sisId2);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetSisId3, &sisId3);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetCount, &count);
    CHBString values[4];
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetValue0, &values[0]);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetValue1, &values[1]);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetValue2, &values[2]);
    readArgument(&commandRequestWriteStringSet, &argumentRequestWriteStringSetValue3, &values[3]);
    CPersistenceStringArray data;
    for (int i = 0; int(i < count && i < 4); i++)
        data.append(values[i]);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x8000000a, consumerClient());
        broker->requestWriteStringSet(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), count, data);
    }
    return 0;
}
