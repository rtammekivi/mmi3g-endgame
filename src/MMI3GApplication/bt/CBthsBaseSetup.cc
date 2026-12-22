/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CtemicBthsApiC1EPKcS1_S1_=0x08fbd978 _Znwj=0x0807e738 _ZN17CtemicBthsCtrlApiC1EPKcS1_i=0x08fd04e4 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */

#include "CBthsBase.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateFBlockAssignment __asm__("d_09d78348");
extern const CHBTraceInfo traceCreateApi __asm__("d_09d78354");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d78378");
extern const CHBTraceInfo traceSetBthsInstance __asm__("d_09d78360");
extern const char msgNoCtrlApi[] __asm__("s_09952be0");
extern const char msgNoApi[] __asm__("s_09952c1c");
extern const char formatHex[] __asm__("s_09952c54");
extern const char formatDecimal[] __asm__("s_09952c58");
extern const char msgAssignment[] __asm__("s_09952c5c");
extern const char msgSendFailed[] __asm__("s_09952c8c");
extern const char msgUpdateDone[] __asm__("s_09952ce4");
extern const char msgCreate[] __asm__("s_09952d0c");
extern const char msgAlreadyCreated[] __asm__("s_09952d28");
extern const char msgNoList[] __asm__("s_09952d54");
extern const char formatInteger[] __asm__("s_09952d74");
extern const char writerName[] __asm__("s_09952d78");
extern const char bthsName[] __asm__("s_09952d80");
extern const char msgWriter[] __asm__("s_09952d88");
extern const char readerName[] __asm__("s_09952db8");
extern const char msgReader[] __asm__("s_09952dc0");
extern const char msgCreateDone[] __asm__("s_09952e00");
extern const char msgBthsList[] __asm__("s_09952e1c");
extern const char msgAlreadyInitiated[] __asm__("s_09952e4c");
extern const char formatRemote[] __asm__("s_09952e98");
extern const char formatBths[] __asm__("s_09952ea4");
extern const char formatBthsCtrl[] __asm__("s_09952eac");
extern const char readerCtrlName[] __asm__("s_09952eb8");

int bthsConnectionType() __asm__("FUN_08fd15e0");
int bthsThreadPriority() __asm__("FUN_08fd15f4");

void CBthsBase::updateFBlockAssignment()
{
    CHBTrace trace(&traceUpdateFBlockAssignment);
    const char *strings[4];
    CHBString fblock;
    CHBString instance;
    if (m_ctrlApi == 0) {
        trace.info(msgNoCtrlApi);
    } else if (m_api == 0) {
        trace.info(msgNoApi);
    } else {
        fblock.format(formatHex, 199);
        instance.format(formatDecimal, m_instance);
        strings[0] = m_remote.c_str();
        strings[1] = fblock.c_str();
        strings[2] = instance.c_str();
        strings[3] = 0;
        trace.info(msgAssignment, strings[0], strings[1], strings[2]);
        if (m_ctrlApi->sendStringArray(strings) == 0)
            trace.info(msgSendFailed);
    }
    trace.info(msgUpdateDone);
}

int CBthsBase::createApi(const char *const *names, unsigned count)
{
    unsigned i = 0;
    CHBTrace trace(&traceCreateApi);
    CHBString threadName;
    trace.info(msgCreate);
    if (m_api) {
        trace.info(msgAlreadyCreated);
        return 0;
    }
    if (((names == 0) | (count == 0)) != 0) {
        trace.info(msgNoList);
        return 0;
    }
    for (; i < count; i++) {
        if (m_remote == CHBString(names[i])) {
            threadName.format(formatInteger, i + 1);
            threadName = CHBString(writerName) + CHBString(bthsName) + threadName;
            trace.info(msgWriter, threadName.c_str(), names[i]);
            threadName.format(formatInteger, i + 1);
            threadName = CHBString(readerName) + CHBString(bthsName) + threadName;
            trace.info(msgReader, threadName.c_str(), m_connection.c_str(), names[i]);
            m_api = new CtemicBthsApi(threadName.c_str(), m_connection.c_str(), names[i]);
            if (m_api)
                m_api->open(m_ctrlApi->connectionType(), &m_listeners);
            break;
        }
    }
    trace.info(msgCreateDone);
    return 1;
}

void CBthsBase::processEvent()
{
    CHBTrace trace(&traceProcessEvent);
    if (m_ctrlApi && m_api == 0) {
        int count;
        const char *const *names = m_ctrlApi->getBthsList(&count);
        trace.info(msgBthsList, count, names);
        if (names && createApi(names, count)) {
            if (m_fblock.length())
                m_ctrlApi->setFBlock(m_fblock.c_str());
            updateFBlockAssignment();
        }
    }
    if (m_api && m_timer && m_timer->isActive())
        m_timer->stop();
}

int CBthsBase::setBthsInstance(int instance, const CHBString &fblock)
{
    CHBTrace trace(&traceSetBthsInstance);
    CHBString threadName;
    if (m_instance || m_ctrlApi) {
        trace.info(msgAlreadyInitiated, instance, m_instance);
        return 0;
    }
    m_instance = instance;
    m_fblock = fblock;
    m_remote.format(formatRemote, instance);
    m_connection.format(formatBths, instance);
    CHBString ctrlName;
    ctrlName.format(formatBthsCtrl, instance);
    threadName.format(formatInteger, instance);
    threadName = CHBString(readerCtrlName) + threadName;
    m_ctrlApi = new CtemicBthsCtrlApi(threadName.c_str(), ctrlName.c_str(), bthsConnectionType());
    m_ctrlApi->setPriority(bthsThreadPriority());
    if (m_ctrlApi) {
        m_ctrlApi->open();
        int count;
        const char *const *names = m_ctrlApi->getBthsList(&count);
        if (names == 0) {
            m_timer = new CHBTimer(this);
            if (m_timer)
                m_timer->start(2000, -1);
        } else if (createApi(names, count)) {
            if (m_fblock.length())
                m_ctrlApi->setFBlock(m_fblock.c_str());
            updateFBlockAssignment();
        }
    }
    return 1;
}
