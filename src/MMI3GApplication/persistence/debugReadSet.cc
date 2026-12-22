/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "debugPersistence.h"

extern const SDebugCommand commandRequestReadIntSet __asm__("d_09d02a28");
extern const SDebugArgument argumentRequestReadIntSetNameSpace0 __asm__("d_09d02a18");
extern const SDebugArgument argumentRequestReadIntSetNameSpace1 __asm__("d_09d02a08");
extern const SDebugArgument argumentRequestReadIntSetSisId0 __asm__("d_09d029f8");
extern const SDebugArgument argumentRequestReadIntSetSisId1 __asm__("d_09d029e8");
extern const SDebugArgument argumentRequestReadIntSetSisId2 __asm__("d_09d029d8");
extern const SDebugArgument argumentRequestReadIntSetSisId3 __asm__("d_09d029c8");
extern const SDebugArgument argumentRequestReadIntSetCount __asm__("d_09d029b8");

extern const SDebugCommand commandRequestReadStringSet __asm__("d_09d028d0");
extern const SDebugArgument argumentRequestReadStringSetNameSpace0 __asm__("d_09d028c0");
extern const SDebugArgument argumentRequestReadStringSetNameSpace1 __asm__("d_09d028b0");
extern const SDebugArgument argumentRequestReadStringSetSisId0 __asm__("d_09d028a0");
extern const SDebugArgument argumentRequestReadStringSetSisId1 __asm__("d_09d02890");
extern const SDebugArgument argumentRequestReadStringSetSisId2 __asm__("d_09d02880");
extern const SDebugArgument argumentRequestReadStringSetSisId3 __asm__("d_09d02870");
extern const SDebugArgument argumentRequestReadStringSetCount __asm__("d_09d02860");

int debugRequestReadIntSet() __asm__("FUN_088f33a0");
int debugRequestReadStringSet() __asm__("FUN_088f34c8");

int debugRequestReadIntSet()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    int count = 0;
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetSisId0, &sisId0);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetSisId1, &sisId1);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetSisId2, &sisId2);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetSisId3, &sisId3);
    readArgument(&commandRequestReadIntSet, &argumentRequestReadIntSetCount, &count);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x80000009, consumerClient());
        broker->requestReadIntSet(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), count);
    }
    return 0;
}

int debugRequestReadStringSet()
{
    long long nameSpace0 = 0;
    long long nameSpace1 = 0;
    long long sisId0 = 0;
    long long sisId1 = 0;
    long long sisId2 = 0;
    long long sisId3 = 0;
    int count = 0;
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetNameSpace0, &nameSpace0);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetNameSpace1, &nameSpace1);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetSisId0, &sisId0);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetSisId1, &sisId1);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetSisId2, &sisId2);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetSisId3, &sisId3);
    readArgument(&commandRequestReadStringSet, &argumentRequestReadStringSetCount, &count);
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x8000000b, consumerClient());
        broker->requestReadStringSet(int(nameSpace0) + (int(nameSpace1) << 16),
            sisId0 + (sisId1 << 16) + (sisId2 << 32) + (sisId3 << 48), count);
    }
    return 0;
}
