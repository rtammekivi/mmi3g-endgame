/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantD1Ev=0x08305d40 _ZN12CHBSqlColumnC1Ev=0x08f5b138 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 __get_errno_ptr=0x0804acc0 unlink=0x0804b1e4 */
#include "CProfileManagerPresCtrl.h"
#include "CHBTimer.h"

extern const CHBTraceInfo traceHandleStartupResult __asm__("d_09cffba4");
extern const CHBTraceInfo traceCloseDatabaseResult __asm__("d_09cffb98");
extern const CHBTraceInfo traceVersionViewChanged __asm__("d_09cffbf8");
extern const CHBTraceInfo traceInitialPhonebookAccess __asm__("d_09cffce8");
extern const CHBTraceInfo traceAttachResult __asm__("d_09cffd48");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09cffb68");
extern const CHBTraceInfo traceFinalizeDeleteDatabase __asm__("d_09cffa18");
extern const CHBTraceInfo traceFinishTidyOutStorages __asm__("d_09cffc64");
extern const CHBTraceInfo traceResponseSetLocale __asm__("d_09cffb74");
extern const char s_0968a49c[];
extern const char s_0968a4a0[];
extern const char s_0968a4cc[];
extern const char s_0968a4dc[];
extern const char s_0968a4f4[];
extern const char s_0968a50c[];
extern const char s_0968a534[];
extern const char s_0968a570[];
extern const char s_0968a57c[];
extern const char s_0968a590[];
extern const char s_0968a600[];
extern const char s_0968a630[];
extern const char s_0968a63c[];
extern const char s_0968a654[];
extern const char s_0968a67c[];
extern const char s_0968b22c[];
extern const char s_0968b24c[];
extern const char s_0968b0e0[];
extern const char s_0968a480[];
extern const char s_0968b0d8[];
extern const char s_0968a6c4[];
extern const char s_0968b20c[];
extern const char s_0968b1f0[];

extern "C" int unlink(const char *path);
extern "C" int *__get_errno_ptr();

bool CProfileManagerPresCtrl::isStartupPossible() const
{
    int availability = m_startupState->availability();
    if (m_startupState->state() == 1 && availability == 2)
        return true;
    return false;
}

bool CProfileManagerPresCtrl::isStartupFailed() const
{
    int availability = m_startupState->availability();
    if (m_startupState->state() == 2 && availability == 2)
        return true;
    return false;
}

void CProfileManagerPresCtrl::startDatabase()
{
    if (isStartupPossible()) {
        start(1, s_0968a49c);
        startWatching();
    } else if (isStartupFailed()) {
        startupResult(2);
    }
}

void CProfileManagerPresCtrl::handleStartupResult(const int &result, const CHBString &message)
{
    CHBTrace trace(&traceHandleStartupResult);
    if (result != 0) {
        trace.error(s_0968a4a0, result, message.c_str());
        if (result != 0) {
            m_removeDatabase = result != 73;
            m_closeRequest = m_dms->execute(this, s_0968a4cc, 0, 0, 0);
            return;
        }
    }
    m_startupFinished = 1;
    connect(0x80000003, 1);
    read(0, 0x20639, 0);
}

void CProfileManagerPresCtrl::closeDatabaseResult(const CHBDmsResult &result)
{
    CHBTrace trace(&traceCloseDatabaseResult);
    if (result.m_code != 0)
        trace.error(s_0968a4dc);
    if (m_removeDatabase != 0 && unlink(s_0968a4f4) != 0)
        trace.error(s_0968a50c, *__get_errno_ptr());
    if (m_startAttempts++ < 5)
        restart();
    else
        trace.error(s_0968a534, 5);
}

void CProfileManagerPresCtrl::requestVersion()
{
    m_versionView = m_dms->createView(this, s_0968a570, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::versionViewChanged()
{
    CHBTrace trace(&traceVersionViewChanged);
    CHBSqlRow row;
    CHBSqlColumn column;
    unsigned version = 0;
    int status = m_versionView->status();
    const CHBSqlColumns *columns = m_versionView->columns();
    if (columns != 0) {
        int count = columns->count();
        int valid = status == 1 && count == 1;
        if (valid) {
            m_versionView->fetchRow(0, &row);
            version = row.value(0).toUInt();
        }
    } else {
        trace.error(s_0968a57c);
    }
    m_versionView->release();
    m_versionView = 0;
    trace.info(s_0968a590, version);
    m_handler->cmdCompleteDbStartup(version);
}

void CProfileManagerPresCtrl::initialPhonebookAccess()
{
    CHBTrace trace(&traceInitialPhonebookAccess);
    if (m_firstAccess == 1) {
        m_firstAccess = 0;
        m_startupTimer->stop();
        trace.info(s_0968a600);
        m_attachRequest = m_dms->attach(this, s_0968a630, s_0968a63c);
    }
}

void CProfileManagerPresCtrl::attachResult(const CHBDmsResult &result)
{
    CHBTrace trace(&traceAttachResult);
    if (result.m_code != 0)
        trace.error(s_0968a654);
    m_devicePidsView = m_dms->createView(this, s_0968a67c, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::finishStartup()
{
    startupResult(1);
    m_jobs.finish();
}

bool CProfileManagerPresCtrl::isObjectAccessReady() const
{
    int availability = m_objectAccessState->availability();
    if (m_objectAccessState->state() != 0 && availability == 2)
        return true;
    return false;
}

void CProfileManagerPresCtrl::processEvent(const CHBTimerEvent *event)
{
    CHBTrace trace(&traceProcessEvent);
    if (*event->m_timer == *m_startupTimer) {
        m_startupTimer->stop();
        if (!isObjectAccessReady())
            trace.warning(s_0968b22c);
        if (m_startupFinished == 0)
            trace.warning(s_0968b24c);
    }
}

void CProfileManagerPresCtrl::finalizeDeleteDatabase(int ok)
{
    CHBTrace trace(&traceFinalizeDeleteDatabase);
    trace.info(s_0968b0e0, s_0968a480, 2430, ok ? s_0968b0d8 : s_0968a6c4);
    deleteDatabaseResult(ok);
}

void CProfileManagerPresCtrl::finishTidyOutStorages()
{
    CHBTrace trace(&traceFinishTidyOutStorages);
    trace.info(s_0968b20c);
    if (m_afterTidyOutStorages) {
        typedef void (*Function)(void *);
        CMemberCall next = memberCall(m_afterTidyOutStorages);
        m_afterTidyOutStorages = 0;
        Function function = (next.m_function & 1)
            ? *(Function *)(*(int *)((char *)this + next.m_offset) + next.m_function - 1)
            : (Function)next.m_function;
        function((char *)this + next.m_offset);
    }
}

void CProfileManagerPresCtrl::responseSetLocale(const CHBDmsResult &result)
{
    CHBTrace trace(&traceResponseSetLocale);
    if (result.m_code != 0)
        trace.error(s_0968b1f0);
    if (m_afterSetLocale) {
        typedef void (*Function)(void *);
        Function function = (memberCall(m_afterSetLocale).m_function & 1)
            ? *(Function *)(*(int *)((char *)this + memberCall(m_afterSetLocale).m_offset) + memberCall(m_afterSetLocale).m_function - 1)
            : (Function)memberCall(m_afterSetLocale).m_function;
        function((char *)this + memberCall(m_afterSetLocale).m_offset);
    }
}
