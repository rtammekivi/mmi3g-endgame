/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 _ZdlPv=0x0807e414 _ZN12CRBDiagTimer4ImplD1Ev=0x093ad154 _ZN12CRBDiagTimer4ImplD0Ev=0x093ad0d8 _ZN12CRBDiagTimer4Impl12timerExpiredEv=0x093acef4 _ZThn36_N12CRBDiagTimer4ImplD1Ev=0x093ad148 _ZThn36_N12CRBDiagTimer4ImplD0Ev=0x093ad0cc _ZThn36_N12CRBDiagTimer4Impl12timerExpiredEv=0x093acee8 _ZTVN12CRBDiagTimer4ImplE=0x09a252f0 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN19CRBDiagAsyncSectionD2Ev=0x093ac884 */
#include "CRBDiagTimer.h"
#include "diagLog.h"

extern "C" int printf(const char *format, ...);

extern const char textStartValues[] __asm__("s_09a25358");
extern const char textStartEnter[] __asm__("s_09a25384");
extern const char textNoFunction[] __asm__("s_09a253e4");
extern const char textExpiredNoExecInfo[] __asm__("s_09a2540c");
extern const char textExpiredBegin[] __asm__("s_09a25450");
extern const char textExpiredError[] __asm__("s_09a25470");
extern const char textExpiredEnd[] __asm__("s_09a25490");

CRBDiagTimer::Impl::~Impl()
{
    delete m_timer;
    m_timer = 0;
}

int CRBDiagTimer::Impl::start(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    if (!values || values->valueCount() != 1) {
        diagError(3842, textStartValues);
        return CRBDiagBlock::ResultError;
    }
    m_interval = values->int32(0);
    m_timer->stop();
    if (!m_isExpiring) {
        remove(0);
        if (!enter(execInfo, 1, 0)) {
            diagError(3843, textStartEnter);
            return CRBDiagBlock::ResultError;
        }
    } else {
        m_isRunning = 1;
    }
    m_timer->start(m_interval, 1);
    return CRBDiagBlock::ResultOutput;
}

int CRBDiagTimer::Impl::onDispatch(const CRBDiagInputRef &input, CDiagParameters **result)
{
    switch (input->function()) {
    case FunctionStart: {
        CDiagParameters *values = input->values();
        return start(input->execInfo(), values);
    }
    case FunctionStop:
        return stop();
    case FunctionExpired:
        return expire(input->execInfo());
    default:
        diagError(3841, textNoFunction);
        return CRBDiagBlock::ResultError;
    }
}

void CRBDiagTimer::Impl::timerExpired()
{
    diagUpdateLevels();
    CRBDiagExecInfo *execInfo = resume(0);
    if (!execInfo) {
        diagError(3845, textExpiredNoExecInfo);
        return;
    }
    diagLog(textExpiredBegin);
    m_isExpiring = 1;
    if (expire(execInfo) == CRBDiagBlock::ResultError)
        printf(textExpiredError);
    if (!m_isRunning)
        leave(0);
    else
        suspend(0, 1);
    m_isRunning = 0;
    m_isExpiring = 0;
    diagLog(textExpiredEnd);
}
