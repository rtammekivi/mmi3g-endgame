/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo traceTriggerDebugCommand __asm__("d_09d0055c");
extern const char msgTriggerDebugCommand[] __asm__("s_09695080");
extern const CHBTraceInfo traceRequestSelectService __asm__("d_09d00544");
extern const char msgRequestSelectService[] __asm__("s_096950f8");

enum DABSelectMode {
    SELECTMODE_UNDEFINED = 0
};

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(const CConsoleCommand &command, const CConsoleArg &arg, int *value) __asm__("FUN_0807c07c");

class CSPHDABTunerProxy {
public:
    void requestSelectService(const DABSelectMode &mode, unsigned sid, unsigned short ensembleId, unsigned char ecc, unsigned short scidi,
                              unsigned char index) __asm__("FUN_0916a574");
};

class CSPHDABTunerEngineeringProxy {
public:
    void requestTriggerDebugCommand(int command, int param1, int param2) __asm__("FUN_0916ecf0");
};

extern CSPHDABTunerProxy *tunerProxy __asm__("d_09a50254");
extern CSPHDABTunerEngineeringProxy *engineeringProxy __asm__("d_09a50250");
extern const CConsoleCommand debugCommand __asm__("d_09d00528");
extern const CConsoleArg debugCommandArg __asm__("d_09d00518");
extern const CConsoleArg debugParam1Arg __asm__("d_09d00508");
extern const CConsoleArg debugParam2Arg __asm__("d_09d004f8");
extern const CConsoleCommand selectCommand __asm__("d_09d004b0");
extern const CConsoleArg selectModeArg __asm__("d_09d004a0");
extern const CConsoleArg selectSidArg __asm__("d_09d00490");
extern const CConsoleArg selectScidiArg __asm__("d_09d00480");
extern const CConsoleArg selectEnsembleIdArg __asm__("d_09d00470");
extern const CConsoleArg selectEccArg __asm__("d_09d00460");
int hasTunerProxy() __asm__("FUN_088b1754");
int hasEngineeringProxy() __asm__("FUN_088b178c");
int callBackTriggerDebugCommand() __asm__("FUN_088b17c4");
int callBackRequestSelectService() __asm__("FUN_088b18f8");

int callBackTriggerDebugCommand()
{
    CHBTrace trace(&traceTriggerDebugCommand);
    int command = 0;
    int param1 = 0;
    int param2 = 0;
    getArgInt(debugCommand, debugCommandArg, &command);
    getArgInt(debugCommand, debugParam1Arg, &param1);
    getArgInt(debugCommand, debugParam2Arg, &param2);
    if (hasEngineeringProxy() == 1) {
        trace.info(msgTriggerDebugCommand, command, param1, param2);
        engineeringProxy->requestTriggerDebugCommand(command, param1, param2);
    }
    return 0;
}

int callBackRequestSelectService()
{
    CHBTrace trace(&traceRequestSelectService);
    int mode, sid, ecc, ensembleId, index;
    mode = 0;
    sid = 0;
    ensembleId = 0;
    ecc = 0;
    index = 0;
    getArgInt(selectCommand, selectModeArg, &mode);
    getArgInt(selectCommand, selectSidArg, &sid);
    getArgInt(selectCommand, selectScidiArg, &ecc);
    getArgInt(selectCommand, selectEnsembleIdArg, &ensembleId);
    getArgInt(selectCommand, selectEccArg, &index);
    if (hasTunerProxy() == 1) {
        trace.info(msgRequestSelectService, mode, sid, ensembleId);
        tunerProxy->requestSelectService((DABSelectMode)mode, sid, ensembleId, 0, ecc, index);
    }
    return 0;
}
