/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCallBackTriggerDebugCommand __asm__("d_09d04f10");
extern const char sCallBackTriggerDebugCommandCommandParam1Param1[] __asm__("s_096e82e4");

class CDebugParameter {
    int m_0[4];
};

class CDebugCommandLine {
public:
    int read(const CDebugParameter &parameter, int &value) __asm__("FUN_0807c07c");

private:
    int m_0;
};

class CDebugCommandClient {
public:
    void requestTriggerDebugCommand(int command, int param1, int param2) __asm__("FUN_091a3688");
};

extern CDebugCommandLine commandLine __asm__("d_09d04ef4");
extern const CDebugParameter commandParameter __asm__("d_09d04ee4");
extern const CDebugParameter firstParameter __asm__("d_09d04ed4");
extern const CDebugParameter secondParameter __asm__("d_09d04ec4");
extern CDebugCommandClient *debugCommandClient __asm__("d_09a5041c");
int isDebugClientConnected() __asm__("FUN_089585d4");
int callBackTriggerDebugCommand() __asm__("FUN_0895860c");

int callBackTriggerDebugCommand()
{
    CHBTrace trace(&traceCallBackTriggerDebugCommand);
    int command = 0;
    int param1 = 0;
    int param2 = 0;
    commandLine.read(commandParameter, command);
    commandLine.read(firstParameter, param1);
    commandLine.read(secondParameter, param2);
    if (isDebugClientConnected() == 1) {
        trace.info(sCallBackTriggerDebugCommandCommandParam1Param1, command, param1, param2);
        debugCommandClient->requestTriggerDebugCommand(command, param1, param2);
    }
    return 0;
}
