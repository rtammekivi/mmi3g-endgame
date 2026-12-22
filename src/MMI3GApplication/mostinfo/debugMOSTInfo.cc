/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SDebugCommand;
struct SDebugArgument;

class CMOSTInfoBroker {
public:
    void requestDeviceInfo(unsigned char instance, const int &description) __asm__("FUN_0919510c");
    void requestFBlockList(unsigned short device) __asm__("FUN_09195150");
    void requestGroup(unsigned char group) __asm__("FUN_09195188");
};

extern const CHBTraceInfo traceRequestDeviceInfo __asm__("d_09d01a3c");
extern const CHBTraceInfo traceRequestFBlockList __asm__("d_09d01a30");
extern const CHBTraceInfo traceRequestGroup __asm__("d_09d01a24");
extern const SDebugCommand commandDeviceInfo __asm__("d_09d01a08");
extern const SDebugArgument argumentInstance __asm__("d_09d019f8");
extern const SDebugArgument argumentDescription __asm__("d_09d019e8");
extern const SDebugCommand commandFBlockList __asm__("d_09d019cc");
extern const SDebugArgument argumentDevice __asm__("d_09d019bc");
extern const SDebugCommand commandGroup __asm__("d_09d019a0");
extern const SDebugArgument argumentGroup __asm__("d_09d01990");
extern CMOSTInfoBroker *broker __asm__("d_09a502c4");

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, int *value) __asm__("FUN_0807c07c");
int connect() __asm__("FUN_088d6148");

int debugRequestDeviceInfo() __asm__("FUN_088d6180");
int debugRequestFBlockList() __asm__("FUN_088d6208");
int debugRequestGroup() __asm__("FUN_088d6274");

int debugRequestDeviceInfo()
{
    CHBTrace trace(&traceRequestDeviceInfo);
    int instance = 0;
    int description = 0;
    readArgument(&commandDeviceInfo, &argumentInstance, &instance);
    readArgument(&commandDeviceInfo, &argumentDescription, &description);
    if (connect() == 1)
        broker->requestDeviceInfo(instance, int(description));
    return 0;
}

int debugRequestFBlockList()
{
    CHBTrace trace(&traceRequestFBlockList);
    int device = 0;
    readArgument(&commandFBlockList, &argumentDevice, &device);
    if (connect() == 1)
        broker->requestFBlockList(device);
    return 0;
}

int debugRequestGroup()
{
    CHBTrace trace(&traceRequestGroup);
    int group = 0;
    readArgument(&commandGroup, &argumentGroup, &group);
    if (connect() == 1)
        broker->requestGroup(group);
    return 0;
}
