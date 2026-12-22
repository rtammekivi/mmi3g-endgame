/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CDisplayable.h"
#include "CHBTrace.h"
#include "CHBString.h"

struct CConsoleCommand;
struct CConsoleArg;
void getArgInt(const CConsoleCommand *command, const CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");

class CSPHDisplayManagementProxy {
public:
    void requestFadeToOpacity(const DisplayableID &id, int display, int opacity, int duration) __asm__("FUN_085f55ac");
    void requestSetPosition(const DisplayableID &id, int display, int x, int y) __asm__("FUN_085f55f8");
    void requestTakeScreenshot(int display, const CHBString &file) __asm__("FUN_085f569c");
};

struct CDisplayablePair {
    DisplayableID m_upper;
    DisplayableID m_lower;
};

CSPHDisplayManagementProxy *getDisplayManagement() __asm__("FUN_085e6bc4");
int lmgrHMIConnect() __asm__("FUN_08513358");
int lmgrHMIDisconnect() __asm__("FUN_0851336c");
int lmgrShowDisplayables(const DisplayableID *ids, int count, int display) __asm__("FUN_085133f8");

int testSetPosition() __asm__("FUN_085e6d38");
int testFade() __asm__("FUN_085e6e8c");
int testShowDisplayable() __asm__("FUN_085e6f40");
int testScreenshot() __asm__("FUN_085e70e8");

extern const char *const lmgrErrorNames[] __asm__("d_09598798");
extern const CDisplayablePair noDisplayables __asm__("d_09595ac0");
extern int screenshotCount __asm__("d_09a38394");
extern const CConsoleCommand commandSetPosition __asm__("d_09ce2234");
extern const CConsoleCommand commandFade __asm__("d_09ce218c");
extern const CConsoleCommand commandShow __asm__("d_09ce2130");
extern const CConsoleArg argumentPositionID __asm__("d_09ce2224");
extern const CConsoleArg argumentPositionDisplay __asm__("d_09ce2214");
extern const CConsoleArg argumentPositionX __asm__("d_09ce2204");
extern const CConsoleArg argumentPositionY __asm__("d_09ce21f4");
extern const CConsoleArg argumentFadeID __asm__("d_09ce217c");
extern const CConsoleArg argumentFadeDisplay __asm__("d_09ce216c");
extern const CConsoleArg argumentFadeOpacity __asm__("d_09ce215c");
extern const CConsoleArg argumentFadeDuration __asm__("d_09ce214c");
extern const CConsoleArg argumentShowUpper __asm__("d_09ce2120");
extern const CConsoleArg argumentShowLower __asm__("d_09ce2110");
extern const CConsoleArg argumentShowDisplay __asm__("d_09ce2100");
extern const CHBTraceInfo traceTestSetPosition __asm__("d_09ce2328");
extern const CHBTraceInfo traceTestFade __asm__("d_09ce2310");
extern const CHBTraceInfo traceTestShow __asm__("d_09ce2304");
extern const CHBTraceInfo traceTestScreenshot __asm__("d_09ce22ec");
extern const char sConnectFailed[] __asm__("s_09595ac8");
extern const char sSwitch[] __asm__("s_09595b0c");
extern const char sShowFailed[] __asm__("s_09595b40");
extern const char sDisconnectFailed[] __asm__("s_09595b84");
extern const char sScreenshotFile[] __asm__("s_09595c00");

int testSetPosition()
{
    CHBTrace trace(&traceTestSetPosition);
    int id = -1;
    int display = -1;
    int x = -1;
    int y = -1;
    CSPHDisplayManagementProxy *proxy = getDisplayManagement();
    getArgInt(&commandSetPosition, &argumentPositionID, &id);
    getArgInt(&commandSetPosition, &argumentPositionDisplay, &display);
    getArgInt(&commandSetPosition, &argumentPositionX, &x);
    getArgInt(&commandSetPosition, &argumentPositionY, &y);
    if (proxy) {
        proxy->requestSetPosition(DisplayableID(id), display, x, y);
        return 0;
    }
    return -1;
}

int testFade()
{
    CHBTrace trace(&traceTestFade);
    int id = -1;
    int display = -1;
    int opacity = -1;
    int duration = -1;
    CSPHDisplayManagementProxy *proxy = getDisplayManagement();
    getArgInt(&commandFade, &argumentFadeID, &id);
    getArgInt(&commandFade, &argumentFadeDisplay, &display);
    getArgInt(&commandFade, &argumentFadeOpacity, &opacity);
    getArgInt(&commandFade, &argumentFadeDuration, &duration);
    if (proxy) {
        proxy->requestFadeToOpacity(DisplayableID(id), display, opacity, duration);
        return 0;
    }
    return -1;
}

int testShowDisplayable()
{
    CHBTrace trace(&traceTestShow);
    CDisplayablePair ids = noDisplayables;
    int display = -1;
    getArgInt(&commandShow, &argumentShowUpper, (int *)&ids.m_upper);
    getArgInt(&commandShow, &argumentShowLower, (int *)&ids.m_lower);
    getArgInt(&commandShow, &argumentShowDisplay, &display);
    int error = lmgrHMIConnect();
    if (error) {
        trace.error(sConnectFailed, lmgrErrorNames[error]);
        return -1;
    }
    trace.info(sSwitch, ids.m_upper, display);
    error = lmgrShowDisplayables(&ids.m_upper, 2, display);
    if (error) {
        trace.error(sShowFailed, lmgrErrorNames[error]);
        return -1;
    }
    error = lmgrHMIDisconnect();
    if (error)
        trace.error(sDisconnectFailed, lmgrErrorNames[error]);
    return 0;
}

int testScreenshot()
{
    CHBTrace trace(&traceTestScreenshot);
    CHBString file;
    file.format(sScreenshotFile, screenshotCount++);
    CSPHDisplayManagementProxy *proxy = getDisplayManagement();
    if (proxy) {
        proxy->requestTakeScreenshot(0, file);
        return 0;
    }
    return -1;
}
