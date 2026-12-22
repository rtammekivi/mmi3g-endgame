/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CSwdlInicTarget.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_updateTrace __asm__("d_09ce5490");
extern const CHBTraceInfo s_openTrace __asm__("d_09ce54e4");
extern const CHBTraceInfo s_versionTrace __asm__("d_09ce54f0");
extern const CHBTraceInfo s_progressTrace __asm__("d_09ce54c0");
extern const char s_inicPath[] __asm__("s_095c9ae4");
extern const char s_firmwarePath[] __asm__("s_095c9a74");
extern const char s_progressError[] __asm__("s_095c9b00");
extern const char s_updateError[] __asm__("s_095c9ac4");
extern const char s_openFailed[] __asm__("s_095c9a94");
extern const char s_noMessage[] __asm__("d_095c9aac");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int stopUpdate(CSwdlWorker *worker) __asm__("FUN_086eee90");
int startWorker(CSwdlWorker *worker, int size) __asm__("FUN_086eed04");

int numberOf(const CASWDLString &text) __asm__("FUN_08609d1c");

void CSwdlInicTarget::updateProgress(int job)
{
    CHBTrace trace(&s_updateTrace);
    if (m_progress.accept(job)) {
        stopTimer();
        startDriver();
        int error = startWorker(m_worker, numberOf(m_name));
        if (error) {
            trace.error(s_updateError, error);
            if (error != 1 || !m_progress.isLast()) {
                m_progress.abort();
                stopUpdate(m_worker);
                updateFailed((unsigned char)(error - 112));
            }
        }
    } else {
        rejectUpdate(job);
    }
}

void CSwdlInicTarget::openFirmware(int part, int size)
{
    CHBTrace trace(&s_openTrace);
    startJob(part, size);
    assignText(m_name, CASWDLString(s_firmwarePath));
    m_version.removeFile(m_name);
    if (!m_version.setName(m_name, 1)) {
        trace.error(s_openFailed, m_name.c_str());
        updateFailed(129);
    }
    setProgress(m_size);
    showMessage(0, CHBString(s_noMessage));
}

void CSwdlInicTarget::resetVersion()
{
    CHBTrace trace(&s_versionTrace);
    m_version.putText(CASWDLString(s_inicPath));
    m_version.store(CASWDLString(s_inicPath));
    startDriver();
    m_size = 0;
    sendState(0, 1);
}

void CSwdlInicTarget::progress(int state)
{
    CHBTrace trace(&s_progressTrace);
    if (state == 200) {
        stopUpdate(m_worker);
        m_version.store(CASWDLString(s_inicPath));
        updateFinished();
    } else if (state == 201) {
        trace.error(s_progressError);
        stopUpdate(m_worker);
        updateFailed(128);
    } else {
        reportPercent(state);
    }
}
