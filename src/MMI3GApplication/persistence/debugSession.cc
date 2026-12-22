/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#include "debugPersistence.h"

extern const SDebugCommand commandEnterEngineeringSession __asm__("d_09d02710");
extern const SDebugArgument argumentEnterEngineeringSession __asm__("d_09d02700");
extern const SDebugCommand commandExitEngineeringSession __asm__("d_09d026e4");
extern const SDebugArgument argumentExitEngineeringSession __asm__("d_09d026d4");

int debugGetVisibleSystemLanguages() __asm__("FUN_088f35f0");
int debugEnterEngineeringSession() __asm__("FUN_088f3810");
int debugExitEngineeringSession() __asm__("FUN_088f3864");

int debugGetVisibleSystemLanguages()
{
    if (connect()) {
        CSPHPersistenceClientBaseBroker *const &current = broker;
        current->request(0x8000000c, consumerClient());
        broker->getVisibleSystemLanguages();
    }
    return 0;
}

int debugEnterEngineeringSession()
{
    int session = 0;
    readArgument(&commandEnterEngineeringSession, &argumentEnterEngineeringSession, &session);
    if (connect())
        broker->requestEnterEngineeringSession(int(session));
    return 0;
}

int debugExitEngineeringSession()
{
    int session = 0;
    readArgument(&commandExitEngineeringSession, &argumentExitEngineeringSession, &session);
    if (connect())
        broker->requestExitEngineeringSession(int(session));
    return 0;
}
