/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTraceSetup.h"

void navTrace(CNavTraceChannel &channel, const char *format, ...) __asm__("FUN_08e832b0");

extern CNavTraceChannel scoutTrace __asm__("d_09bf0114");
extern CNavTraceChannel scoutErrorTrace __asm__("d_09c41624");
extern CNavTraceChannel scoutOptionTrace __asm__("d_09c41614");
extern const char s_scout[] __asm__("s_094265c4");
extern const char s_scoutModule[] __asm__("s_09426b8c");
extern const char s_useTwidMap[] __asm__("s_09426b90");
extern const char s_useNewOptions[] __asm__("s_09426ba4");
extern int isScoutTraceReady __asm__("d_09a32a8c");
extern bool isScoutReady __asm__("d_09a32a90");

void setupScout() __asm__("FUN_08238ff0");
void setupScoutTrace() __asm__("FUN_082384b8");

void setupScoutTrace()
{
    if (!isScoutTraceReady) {
        scoutTrace.setup(4, s_scout, 1, 1, 1, 0, 0, 0);
        setupScout();
        isScoutTraceReady = 1;
    }
}

void setupScout()
{
    if (!isScoutReady) {
        scoutErrorTrace.setup(4, s_scoutModule, 1, 1, 1, 0, 2, 0);
        scoutOptionTrace.setup(4, s_scoutModule, 1, 1, 1, 0, 0, 0);
        isScoutReady = true;
        navTrace(scoutOptionTrace, s_useTwidMap);
        navTrace(scoutOptionTrace, s_useNewOptions);
    }
}

extern CNavTraceChannel ndlDebugTrace __asm__("d_09bf0030");
extern CNavTraceChannel ndlTrace __asm__("d_09bf0020");
extern CNavTraceChannel ndlWarningTrace __asm__("d_09bf0010");
extern CNavTraceChannel ndlErrorTrace __asm__("d_09bf0000");
extern CNavTraceChannel ndlTimeTrace __asm__("d_09befff0");
extern CNavTraceChannel ndlTestTrace __asm__("d_09beffe0");
extern const char s_ndl[] __asm__("s_094263c0");
extern bool showsNdlLoad __asm__("d_09874988");
extern CNavTraceChannel *ndlLoadTrace __asm__("d_09a32a7c");

void setupNdlTrace() __asm__("FUN_08237e94");

void setupNdlTrace()
{
    ndlDebugTrace.setup(22, s_ndl, 1, 3, 0, 0, 0, 0);
    ndlTrace.setup(22, s_ndl, 1, 1, 1, 0, 1, 0);
    ndlWarningTrace.setup(22, s_ndl, 1, 1, 1, 0, 2, 0);
    ndlErrorTrace.setup(22, s_ndl, 1, 1, 1, 0, 3, 0);
    ndlTimeTrace.setup(22, s_ndl, 1, 0, 1, 0, 4, 0);
    ndlTestTrace.setup(22, s_ndl, 1, 0, 1, 0, 5, 1);
    ndlLoadTrace = showsNdlLoad ? &ndlTrace : &ndlDebugTrace;
}
