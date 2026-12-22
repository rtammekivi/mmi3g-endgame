/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CGMmeDBJobReindexC1EP10CMmeConfigii=0x083e9bf8 _ZN17CGMmeDBJobReindexC1EP10CMmeConfigiRK9CHBStringS4_ii=0x083e9b3c _ZN16CGMmeDBJobBackupC1EP10CMmeConfigii=0x083ea7e0 _ZN16CGMmeDBJobBackupC1EP10CMmeConfigib=0x083ea87c _ZN20CGMmeDBJobGetVersionC1EP10CMmeConfigii=0x083e86dc */
#include "CGMmeDBImpl.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cda148");
extern const CHBTraceInfo traceDms __asm__("d_09cda13c");
extern const char sAbortReindexFailed[] __asm__("s_094f9500");
extern const char sBackupFailed[] __asm__("s_094f951c");
extern const char sAbortBackupFailed[] __asm__("s_094f9534");
extern const char sGetVersionFailed[] __asm__("s_094f9550");
extern const char sSetLocaleReceived[] __asm__("s_094f9574");
extern const char sSetLocaleError[] __asm__("s_094f95a8");
extern const char sSetCollationReceived[] __asm__("s_094f95d8");
extern const char sJobFailed[] __asm__("s_094f9618");
extern const char sSetCollationError[] __asm__("s_094f962c");
extern const char sDmsError[] __asm__("s_094f9668");

enum ELocaleResult {
    LOCALE_OK = 0,
    LOCALE_NOT_EXECUTED = 4,
    LOCALE_FAILED = 5,
    LOCALE_UNKNOWN = 6
};

static inline int dmsCollationLevel(int level)
{
    switch (level) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return 3;
}

void CGMmeDBImpl::abortReindex()
{
    CHBTrace trace(&traceRequest);
    CGMmeJob *job = new CGMmeDBJobReindex(m_devCtrl->config(), -1, 1);
    CJobId id = m_devCtrl->abortJobs().add(job);
    if (invalidJobId == id)
        trace.error(sAbortReindexFailed);
}

void CGMmeDBImpl::backup(const int &database)
{
    CHBTrace trace(&traceRequest);
    int session = m_if.stub().deferRequest();
    CGMmeJob *job = new CGMmeDBJobBackup(m_devCtrl->config(), session, database);
    CJobId id = m_devCtrl->jobs().add(job);
    if (invalidJobId == id) {
        m_if.stub().resumeRequest(session);
        m_if.responseBackup(5);
        trace.error(sBackupFailed);
    }
}

void CGMmeDBImpl::abortBackup()
{
    CHBTrace trace(&traceRequest);
    CGMmeJob *job = new CGMmeDBJobBackup(m_devCtrl->config(), -1, true);
    CJobId id = m_devCtrl->abortJobs().add(job);
    if (invalidJobId == id)
        trace.error(sAbortBackupFailed);
}

void CGMmeDBImpl::getVersion(const int &database)
{
    CHBTrace trace(&traceRequest);
    int session = m_if.stub().deferRequest();
    CGMmeJob *job = new CGMmeDBJobGetVersion(m_devCtrl->config(), session, database);
    CJobId id = m_devCtrl->jobs().add(job);
    if (invalidJobId == id)
        trace.error(sGetVersionFailed, databaseName(database));
}

void CGMmeDBImpl::onVersionRead(const CDBVersionMessage &message)
{
    if (message.m_session > 0) {
        m_if.stub().resumeRequest(message.m_session);
        m_if.responseVersion(message.m_version);
    }
    if (invalidJobId == m_job || m_devCtrl->jobs().isFinished(m_job))
        m_job = invalidJobId;
}

void CGMmeDBImpl::onDmsAdministrationEvent(const CDmsAdministrationMessage &message)
{
    CHBTrace trace(&traceDms);
    int result = LOCALE_FAILED;
    if (m_proxy) {
        switch (message.m_id) {
        case 0x80000004:
            trace.info(sSetLocaleReceived);
            if (message.m_kind == 0x200) {
                int state = m_proxy->m_responseState;
                const int &error = m_proxy->m_error;
                if (state != 2)
                    break;
                if (error == 0) {
                    m_proxy->setCollationKeyLevel(this, dmsCollationLevel(m_collationLevel));
                    result = LOCALE_OK;
                } else {
                    trace.error(sSetLocaleError, error);
                    switch (error) {
                    case 57:
                        result = LOCALE_UNKNOWN;
                        break;
                    case 58:
                        result = LOCALE_FAILED;
                        break;
                    }
                }
            }
            break;
        case 0x80000009:
            trace.info(sSetCollationReceived);
            if (message.m_kind == 0x200) {
                int state = m_proxy->m_responseState;
                const int &error = m_proxy->m_error;
                if (state != 2)
                    break;
                if (error == 0) {
                    CGMmeJob *job = new CGMmeDBJobReindex(m_devCtrl->config(), -1, m_locale, m_charset,
                                                          m_collationLevel, m_useICU);
                    m_job = m_devCtrl->jobs().add(job);
                    if (invalidJobId == m_job) {
                        result = LOCALE_NOT_EXECUTED;
                        trace.error(sJobFailed);
                    } else {
                        result = LOCALE_OK;
                    }
                } else {
                    trace.error(sSetCollationError, error);
                }
            }
            break;
        }
    }
    if (result) {
        trace.error(sDmsError);
        m_if.responseSetLocale(result);
        if (invalidJobId.isSame(m_job) <= 0)
            m_devCtrl->jobs().cancel(m_job);
    }
}

void CGMmeDBImpl::setReady(int ready)
{
    if (ready) {
        if (!m_checked)
            checkDatabase();
        if (m_localePending)
            setLocale(m_locale, m_charset, m_collationLevel, 0);
    }
}
