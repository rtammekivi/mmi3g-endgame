/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum {
    DISPLAYABLE_REAR_VIEW_CAMERA = 17,
    DISPLAYABLE_DVD_VIDEO = 25,
    DISPLAYABLE_TV_TUNER = 26,
    DISPLAYABLE_AMI = 27,
    DISPLAYABLE_TV_AUX1 = 29,
    DISPLAYABLE_TV_AUX2 = 30,
    DISPLAYABLE_31 = 31,
    DISPLAYABLE_SIDE_VIEW_CAMERA = 32
};

enum {
    VIDEO_SOURCE_NONE = 0,
    VIDEO_SOURCE_REAR_VIEW_CAMERA = 2,
    VIDEO_SOURCE_TV_TUNER = 3,
    VIDEO_SOURCE_DVD = 4,
    VIDEO_SOURCE_AMI = 11,
    VIDEO_SOURCE_SIDE_VIEW_CAMERA = 15,
    VIDEO_SOURCE_TV_AUX1 = 17,
    VIDEO_SOURCE_TV_AUX2 = 18,
    VIDEO_SOURCE_19 = 19
};

enum {
    VIDEO_SINK_NONE = 0,
    VIDEO_SINK_DISPLAY = 1
};

class CDisplayManagementDevCtrl {
public:
    int mapVideoSource(const int &cid) __asm__("FUN_085e6a98");
    int mapVideoSink(const int &display) __asm__("FUN_085e6b28");
};

extern const CHBTraceInfo traceMapVideoSource __asm__("d_09ce237c");
extern const CHBTraceInfo traceMapVideoSink __asm__("d_09ce2370");
extern const char msgNoExternalVideoSource[] __asm__("s_095959f0");
extern const char msgUnsupportedDisplay[] __asm__("s_09595a28");

int CDisplayManagementDevCtrl::mapVideoSource(const int &cid)
{
    CHBTrace trace(&traceMapVideoSource);
    int source = VIDEO_SOURCE_NONE;
    switch (cid) {
    case DISPLAYABLE_DVD_VIDEO:
        source = VIDEO_SOURCE_DVD;
        break;
    case DISPLAYABLE_REAR_VIEW_CAMERA:
        source = VIDEO_SOURCE_REAR_VIEW_CAMERA;
        break;
    case DISPLAYABLE_SIDE_VIEW_CAMERA:
        source = VIDEO_SOURCE_SIDE_VIEW_CAMERA;
        break;
    case DISPLAYABLE_TV_TUNER:
        source = VIDEO_SOURCE_TV_TUNER;
        break;
    case DISPLAYABLE_AMI:
        source = VIDEO_SOURCE_AMI;
        break;
    case DISPLAYABLE_TV_AUX1:
        source = VIDEO_SOURCE_TV_AUX1;
        break;
    case DISPLAYABLE_TV_AUX2:
        source = VIDEO_SOURCE_TV_AUX2;
        break;
    case DISPLAYABLE_31:
        source = VIDEO_SOURCE_19;
        break;
    default:
        trace.error(msgNoExternalVideoSource, cid);
        break;
    }
    return source;
}

int CDisplayManagementDevCtrl::mapVideoSink(const int &display)
{
    CHBTrace trace(&traceMapVideoSink);
    int sink = VIDEO_SINK_NONE;
    if (display == 0)
        sink = VIDEO_SINK_DISPLAY;
    else
        trace.error(msgUnsupportedDisplay, display);
    return sink;
}
