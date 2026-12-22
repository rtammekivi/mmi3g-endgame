/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CVideoLayoutC1Ev=0x08f76090 */
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

struct CConsoleCommand;
struct CConsoleArg;

extern const CHBTraceInfo traceVideoFormatCommand __asm__("d_09cf8438");
extern const char sZoneDevCtrl[] __asm__("s_095edec8");
extern const char sSetVideoFormat[] __asm__("s_095eded8");
extern CConsoleCommand commandSetVideoFormat __asm__("d_09cf8094");
extern CConsoleArg argSourceTop __asm__("d_09cf8084");
extern CConsoleArg argSourceBottom __asm__("d_09cf8074");
extern CConsoleArg argSourceLeft __asm__("d_09cf8064");
extern CConsoleArg argSourceRight __asm__("d_09cf8054");
extern CConsoleArg argTop __asm__("d_09cf8044");
extern CConsoleArg argBottom __asm__("d_09cf8034");
extern CConsoleArg argLeft __asm__("d_09cf8024");
extern CConsoleArg argRight __asm__("d_09cf8014");

void getArgInt(CConsoleCommand *command, CConsoleArg *arg, int *value) __asm__("FUN_0807c07c");
CPMMEPlayer *lookupZone(const char *name) __asm__("FUN_08461f58");
int consoleSetVideoFormat() __asm__("FUN_0877f848");

enum { VIDEOFORMAT_USER = 5 };

int consoleSetVideoFormat()
{
    CHBTrace trace(&traceVideoFormatCommand);
    int format = VIDEOFORMAT_USER;
    CVideoLayout layout;
    int sourceTop = 0;
    int sourceBottom = 479;
    int sourceLeft = 0;
    int sourceRight = 799;
    int top = 0;
    int bottom = 479;
    int left = 0;
    int right = 799;
    getArgInt(&commandSetVideoFormat, &argSourceTop, &sourceTop);
    getArgInt(&commandSetVideoFormat, &argSourceBottom, &sourceBottom);
    getArgInt(&commandSetVideoFormat, &argSourceLeft, &sourceLeft);
    getArgInt(&commandSetVideoFormat, &argSourceRight, &sourceRight);
    getArgInt(&commandSetVideoFormat, &argTop, &top);
    getArgInt(&commandSetVideoFormat, &argBottom, &bottom);
    getArgInt(&commandSetVideoFormat, &argLeft, &left);
    getArgInt(&commandSetVideoFormat, &argRight, &right);
    layout.m_srcTop = sourceTop;
    layout.m_srcBottom = sourceBottom;
    layout.m_srcLeft = sourceLeft;
    layout.m_srcRight = sourceRight;
    layout.m_dstTop = top;
    layout.m_dstBottom = bottom;
    layout.m_dstLeft = left;
    layout.m_dstRight = right;
    CPMMEPlayer *zone = lookupZone(sZoneDevCtrl);
    trace.info(sSetVideoFormat, layout.m_srcTop, layout.m_srcBottom, layout.m_srcLeft, layout.m_srcRight, layout.m_dstTop,
               layout.m_dstBottom, layout.m_dstLeft, layout.m_dstRight);
    zone->setVideoFormat(format, layout);
    return 0;
}
