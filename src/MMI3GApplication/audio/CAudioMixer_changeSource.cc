/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMixerSteps __asm__("d_09cd94fc");

static inline int isMainAudioSource(int source)
{
    switch (source) {
    case 224:
    case 226:
    case 233:
    case 234:
        return true;
    default:
        return false;
    }
}

static inline int isMainAnnouncementSource(int source)
{
    switch (source) {
    case 221:
    case 225:
    case 227:
    case 235:
        return true;
    default:
        return false;
    }
}

static inline int isRearAudioSource(int source)
{
    switch (source) {
    case 116:
    case 128:
    case 130:
    case 208:
        return true;
    default:
        return false;
    }
}

static inline int isRearAnnouncementSource(int source)
{
    switch (source) {
    case 122:
    case 129:
    case 131:
    case 209:
        return true;
    default:
        return false;
    }
}

class CAudioMixer {
public:
    int canChangeSource(int current, int next) __asm__("FUN_0837b978");
};

int CAudioMixer::canChangeSource(int current, int next)
{
    CHBTrace trace(&traceMixerSteps);
    if (isMainAudioSource(current) && isMainAudioSource(next))
        return 1;
    if (isMainAnnouncementSource(current) && isMainAnnouncementSource(next))
        return 1;
    if (isRearAudioSource(current) && isRearAudioSource(next))
        return 1;
    if (isRearAnnouncementSource(current) && isRearAnnouncementSource(next))
        return 1;
    return 0;
}
