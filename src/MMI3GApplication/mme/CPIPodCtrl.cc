/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Z10hbListCopyI14CPIPodTrackRefEvPT_PKS1_i=0x0878b434 _ZN7CHBListI14CPIPodTrackRefE7reserveEi=0x0878b4b0 _ZN7CHBListI14CPIPodTrackRefE6resizeEiRKS0_=0x0878b524 _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 */
#include "CHBList.h"
#include "CHBTrace.h"
#include "CPIPodCtrl.h"

extern const CHBTraceInfo traceSkipFolder __asm__("d_09cf89d4");
extern const CHBTraceInfo traceRestartAt __asm__("d_09cf8a40");
extern const CHBTraceInfo traceRequestChangeFolder __asm__("d_09cf8a1c");
extern const CHBTraceInfo traceRequestPlaylist __asm__("d_09cf8a04");
extern const CHBTraceInfo traceRequestSetRating __asm__("d_09cf89f8");
extern const CHBTraceInfo traceRequestFullyQualifiedName __asm__("d_09cf89ec");
extern const CHBTraceInfo traceSetActive __asm__("d_09cf8a58");
extern const char msgEnabled[] __asm__("s_095f4628");
extern const char msgDisabled[] __asm__("s_095f4630");
extern const char msgSetActive[] __asm__("s_095f463c");
extern const char msgRestartAt[] __asm__("s_095f46b8");
extern const char msgSetRating[] __asm__("s_095f4514");
extern const char msgFullyQualifiedName[] __asm__("s_095f455c");
extern const char strEmpty[] __asm__("s_095f45ac");

void CPIPodCtrl::skipFolder(const CPFolderPath &, const CPlayPosition &, int)
{
    CHBTrace trace(&traceSkipFolder);
}

void CPIPodCtrl::restartAt(const long long &)
{
    CHBTrace trace(&traceRestartAt);
    trace.error(msgRestartAt);
}

void CPIPodCtrl::requestChangeFolder(const void *folder)
{
    CHBTrace trace(&traceRequestChangeFolder);
    list().requestChangeFolder(folder);
}

void CPIPodCtrl::requestPlaylist(int a, int b, int c, int d)
{
    CHBTrace trace(&traceRequestPlaylist);
    list().requestPlaylist(a, b, c, d);
}

void CPIPodCtrl::requestSetRating(const long long &entryID, const unsigned &rating)
{
    CHBTrace trace(&traceRequestSetRating);
    trace.warning(msgSetRating, rating, entryID);
    m_responses->responseRating(entryID, rating);
}

void CPIPodCtrl::requestFullyQualifiedName(const long long &entry)
{
    CHBTrace trace(&traceRequestFullyQualifiedName);
    trace.warning(msgFullyQualifiedName, entry);
    m_responses->responseFullyQualifiedName(entry, CHBString(strEmpty));
}

void CPIPodCtrl::listen()
{
    void *listener = this ? (char *)this + 4 : 0;
    m_hub->addListener(0x80000001, listener);
}

void CPIPodCtrl::unlisten()
{
    void *listener = this ? (char *)this + 4 : 0;
    m_hub->removeListener(listener);
}

void CPIPodCtrl::setActive(const int &active)
{
    CHBTrace trace(&traceSetActive);
    trace.info(msgSetActive, active ? msgEnabled : msgDisabled);
    if (active == 1) {
        listen();
        data().setActive(active);
        list().setActive(active);
    } else {
        data().setActive(active);
        list().setActive(active);
        reset();
    }
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileCtrl[] __asm__("s_095f47f0");

struct CPIPodTrackRef {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileCtrl);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CPIPodTrackRef>(CPIPodTrackRef *dst, const CPIPodTrackRef *src, int n);
template void CHBList<CPIPodTrackRef>::reserve(int n);
template void CHBList<CPIPodTrackRef>::resize(int n, const CPIPodTrackRef &fill);
