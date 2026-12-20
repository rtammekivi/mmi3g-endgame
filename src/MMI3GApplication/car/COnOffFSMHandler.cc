/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiSystemFlags __asm__("d_09d02128");

struct COnOffFSMHandler {
    char pad[412];
    int displayOn;
    int audioOn;
    char pad2[640 - 420];
    int diagnosis;
    void updateSystemFlags(int state) __asm__("FUN_088dfaa8");
};

void COnOffFSMHandler::updateSystemFlags(int state)
{
    CHBTrace t(&tiSystemFlags);
    switch (state) {
    case 6:
        displayOn = 1;
        audioOn = 1;
        break;
    case 7:
        displayOn = 0;
        break;
    case 4:
        audioOn = 1;
        break;
    case 5:
        displayOn = 0;
        audioOn = 0;
        break;
    case 19:
        diagnosis = 0;
        break;
    case 20:
        diagnosis = 1;
        break;
    }
}
