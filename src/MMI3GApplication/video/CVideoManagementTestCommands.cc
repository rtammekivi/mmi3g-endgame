/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CConsoleCommand;
struct CConsoleArg;

void getArgInt(CConsoleCommand *command, CConsoleArg *argument, int *value) __asm__("FUN_0807c07c");

enum { COMMAND_FAILED = -1 };

class CSGVideoManagementProxy {
public:
    static CSGVideoManagementProxy *createProxy(const char *roleName) __asm__("FUN_0847dc20");
    static void destroyProxy(CSGVideoManagementProxy *proxy) __asm__("FUN_0847dc64");
    void setFocus(const unsigned char &source, const unsigned char &sink, int visible) __asm__("FUN_0847ddfc");
    void switchVideo(const unsigned char &source, const unsigned char &sink, const int &mode, unsigned char viewport,
                     int request) __asm__("FUN_0847de4c");
    void setBrightness(const unsigned char &source, const unsigned char &sink, signed char value) __asm__("FUN_0847e000");
    void setVideoStandard(const unsigned char &source, const unsigned char &sink, const int &standard) __asm__("FUN_0847e184");
    void setViewport(const unsigned char &source, const unsigned char &sink, short x, short y, short width, short height) __asm__("FUN_0847e218");
    void setVideoFocus(const unsigned char &source, const unsigned char &sink, unsigned char watchdog, int enable, short x, short y) __asm__("FUN_0847e294");
};

extern const CHBTraceInfo traceVideoTest __asm__("d_09cdbeb4");
extern const char videoTestRole[] __asm__("s_09510970");
extern CConsoleCommand commandSwitchVideo __asm__("d_09cdbe10");
extern CConsoleArg argumentSwitchVideoSource __asm__("d_09cdbe00");
extern CConsoleArg argumentSwitchVideoSink __asm__("d_09cdbdf0");
extern CConsoleArg argumentSwitchVideoMode __asm__("d_09cdbde0");
extern CConsoleArg argumentSwitchVideoViewport __asm__("d_09cdbdd0");
extern CConsoleArg argumentSwitchVideoRequest __asm__("d_09cdbdc0");
extern const char msgSwitchVideo[] __asm__("s_095109bc");
extern CConsoleCommand commandCombinedSwitchFocus __asm__("d_09cdbda4");
extern CConsoleArg argumentCombinedSwitchFocusHwSource __asm__("d_09cdbd94");
extern CConsoleArg argumentCombinedSwitchFocusLogSource __asm__("d_09cdbd84");
extern CConsoleArg argumentCombinedSwitchFocusSink __asm__("d_09cdbd74");
extern CConsoleArg argumentCombinedSwitchFocusMode __asm__("d_09cdbd64");
extern CConsoleArg argumentCombinedSwitchFocusViewport __asm__("d_09cdbd54");
extern CConsoleArg argumentCombinedSwitchFocusRequestSwitch __asm__("d_09cdbd44");
extern CConsoleArg argumentCombinedSwitchFocusRequestFocus __asm__("d_09cdbd34");
extern const char msgCombinedSwitchFocus[] __asm__("s_09510a08");
extern CConsoleCommand commandVideoFocus __asm__("d_09cdbd18");
extern CConsoleArg argumentVideoFocusSource __asm__("d_09cdbd08");
extern CConsoleArg argumentVideoFocusSink __asm__("d_09cdbcf8");
extern CConsoleArg argumentVideoFocusWatchdog __asm__("d_09cdbce8");
extern CConsoleArg argumentVideoFocusEnable __asm__("d_09cdbcd8");
extern CConsoleArg argumentVideoFocusX __asm__("d_09cdbcc8");
extern CConsoleArg argumentVideoFocusY __asm__("d_09cdbcb8");
extern const char msgVideoFocus[] __asm__("s_09510a7c");
extern CConsoleCommand commandSetVideoStandard __asm__("d_09cdbc9c");
extern CConsoleArg argumentSetVideoStandardSource __asm__("d_09cdbc8c");
extern CConsoleArg argumentSetVideoStandardSink __asm__("d_09cdbc7c");
extern CConsoleArg argumentSetVideoStandardStandard __asm__("d_09cdbc6c");
extern const char msgSetVideoStandard[] __asm__("s_09510ad4");
extern CConsoleCommand commandSetVideoViewport __asm__("d_09cdbc50");
extern CConsoleArg argumentSetVideoViewportSource __asm__("d_09cdbc40");
extern CConsoleArg argumentSetVideoViewportSink __asm__("d_09cdbc30");
extern CConsoleArg argumentSetVideoViewportX __asm__("d_09cdbc20");
extern CConsoleArg argumentSetVideoViewportY __asm__("d_09cdbc10");
extern CConsoleArg argumentSetVideoViewportWidth __asm__("d_09cdbc00");
extern CConsoleArg argumentSetVideoViewportHeight __asm__("d_09cdbbf0");
extern const char msgSetVideoViewport[] __asm__("s_09510b14");
extern CConsoleCommand commandSetBrightness __asm__("d_09cdbbd4");
extern CConsoleArg argumentSetBrightnessSource __asm__("d_09cdbbc4");
extern CConsoleArg argumentSetBrightnessSink __asm__("d_09cdbbb4");
extern CConsoleArg argumentSetBrightnessValue __asm__("d_09cdbba4");
extern const char msgSetBrightness[] __asm__("s_09510b68");

int testSwitchVideo(int status) __asm__("FUN_08427870");
int testSwitchVideo(int status)
{
    CHBTrace trace(&traceVideoTest);
    int result = status;
    int source = -1;
    int sink = -1;
    int mode = -1;
    int viewport = -1;
    int request = -1;
    getArgInt(&commandSwitchVideo, &argumentSwitchVideoSource, &source);
    getArgInt(&commandSwitchVideo, &argumentSwitchVideoSink, &sink);
    getArgInt(&commandSwitchVideo, &argumentSwitchVideoMode, &mode);
    getArgInt(&commandSwitchVideo, &argumentSwitchVideoViewport, &viewport);
    getArgInt(&commandSwitchVideo, &argumentSwitchVideoRequest, &request);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgSwitchVideo, source, sink, mode, viewport, request);
        if (mode == 0) {
            proxy->switchVideo((unsigned char)source, (unsigned char)sink, 0, viewport, request > 0);
        } else if (mode == 1) {
            proxy->switchVideo((unsigned char)source, (unsigned char)sink, 1, viewport, request > 0);
        } else if (mode == 2) {
            proxy->switchVideo((unsigned char)source, (unsigned char)sink, 2, viewport, request > 0);
        } else if (mode == 3) {
            proxy->switchVideo((unsigned char)source, (unsigned char)sink, 3, viewport, request > 0);
        } else {
            result = COMMAND_FAILED;
        }
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return result;
}

int testCombinedSwitchFocus(int status) __asm__("FUN_08427a28");
int testCombinedSwitchFocus(int status)
{
    CHBTrace trace(&traceVideoTest);
    int result = status;
    int hwSource = -1;
    int logSource = -1;
    int sink = -1;
    int mode = -1;
    int viewport = -1;
    int requestSwitch = -1;
    int requestFocus = -1;
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusHwSource, &hwSource);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusLogSource, &logSource);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusSink, &sink);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusMode, &mode);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusViewport, &viewport);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusRequestSwitch, &requestSwitch);
    getArgInt(&commandCombinedSwitchFocus, &argumentCombinedSwitchFocusRequestFocus, &requestFocus);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgCombinedSwitchFocus, hwSource, logSource, sink, mode, viewport, requestSwitch, requestFocus);
        if (mode == 0) {
            proxy->switchVideo((unsigned char)hwSource, (unsigned char)sink, 0, viewport, requestSwitch > 0);
        } else if (mode == 1) {
            proxy->switchVideo((unsigned char)hwSource, (unsigned char)sink, 1, viewport, requestSwitch > 0);
        } else if (mode == 2) {
            proxy->switchVideo((unsigned char)hwSource, (unsigned char)sink, 2, viewport, requestSwitch > 0);
        } else if (mode == 3) {
            proxy->switchVideo((unsigned char)hwSource, (unsigned char)sink, 3, viewport, requestSwitch > 0);
        } else {
            result = COMMAND_FAILED;
        }
        if (result != COMMAND_FAILED) {
            proxy->setFocus((unsigned char)logSource, (unsigned char)sink, requestFocus > 0);
            result = status;
        }
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return result;
}

int testVideoFocus(int status) __asm__("FUN_08427c34");
int testVideoFocus(int status)
{
    CHBTrace trace(&traceVideoTest);
    int source = -1;
    int sink = -1;
    int watchdog = -1;
    int enable = -1;
    int x = -1;
    int y = -1;
    getArgInt(&commandVideoFocus, &argumentVideoFocusSource, &source);
    getArgInt(&commandVideoFocus, &argumentVideoFocusSink, &sink);
    getArgInt(&commandVideoFocus, &argumentVideoFocusWatchdog, &watchdog);
    getArgInt(&commandVideoFocus, &argumentVideoFocusEnable, &enable);
    getArgInt(&commandVideoFocus, &argumentVideoFocusX, &x);
    getArgInt(&commandVideoFocus, &argumentVideoFocusY, &y);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgVideoFocus, source, sink, watchdog, enable, x, y);
        proxy->setVideoFocus((unsigned char)source, (unsigned char)sink, watchdog, enable > 0, x, y);
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return status;
}

int testSetVideoStandard(int status) __asm__("FUN_08427d54");
int testSetVideoStandard(int status)
{
    CHBTrace trace(&traceVideoTest);
    int result = status;
    int source = -1;
    int sink = -1;
    int standard = -1;
    getArgInt(&commandSetVideoStandard, &argumentSetVideoStandardSource, &source);
    getArgInt(&commandSetVideoStandard, &argumentSetVideoStandardSink, &sink);
    getArgInt(&commandSetVideoStandard, &argumentSetVideoStandardStandard, &standard);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgSetVideoStandard, source, sink, standard);
        if (standard == 0) {
            proxy->setVideoStandard((unsigned char)source, (unsigned char)sink, 0);
        } else if (standard == 1) {
            proxy->setVideoStandard((unsigned char)source, (unsigned char)sink, 1);
        } else {
            result = COMMAND_FAILED;
        }
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return result;
}

int testSetVideoViewport(int status) __asm__("FUN_08427e58");
int testSetVideoViewport(int status)
{
    CHBTrace trace(&traceVideoTest);
    int source = -1;
    int sink = -1;
    int x = -1;
    int y = -1;
    int width = -1;
    int height = -1;
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportSource, &source);
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportSink, &sink);
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportX, &x);
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportY, &y);
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportWidth, &width);
    getArgInt(&commandSetVideoViewport, &argumentSetVideoViewportHeight, &height);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgSetVideoViewport, source, sink, x, y, width, height);
        proxy->setViewport((unsigned char)source, (unsigned char)sink, x, y, width, height);
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return status;
}

int testSetBrightness(int status) __asm__("FUN_08427f78");
int testSetBrightness(int status)
{
    CHBTrace trace(&traceVideoTest);
    int source = -1;
    int sink = -1;
    int value = -1;
    getArgInt(&commandSetBrightness, &argumentSetBrightnessSource, &source);
    getArgInt(&commandSetBrightness, &argumentSetBrightnessSink, &sink);
    getArgInt(&commandSetBrightness, &argumentSetBrightnessValue, &value);
    CSGVideoManagementProxy *proxy = CSGVideoManagementProxy::createProxy(videoTestRole);
    if (proxy) {
        trace.info(msgSetBrightness, source, sink, value);
        proxy->setBrightness((unsigned char)source, (unsigned char)sink, value);
        CSGVideoManagementProxy::destroyProxy(proxy);
    }
    return status;
}
