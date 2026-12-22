/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN14CHBSqlJobTraceC1EP14CHBSqlDatabaseP17CHBDmsTraceOutputi=0x08317954 _ZN14CHBSqlJobTraceC1EP14CHBSqlDatabaseP19CHBDmsProfileOutputi=0x08317998 _ZN14CHBSqlJobTraceC1EP14CHBSqlDatabasei=0x083179dc _ZN15CHBSqlJobBackupC1EiiP14CHBSqlDatabase=0x08321080 _ZN17CHBDmsTraceOutputC1ERKiRK9CHBString=0x08308da0 _ZN19CHBDmsProfileOutputC1ERKiRK9CHBStringj=0x08323e90 _ZN20CHBSqlJobGetMetadataC1EiiP14CHBSqlDatabase=0x08319d40 _ZN31CHBSqlJobChangeCollationSettingC1ERKiP14CHBSqlDatabasePK16CHBDmsCollationsRK9CHBStringS9_=0x08317e74 _ZN31CHBSqlJobChangeCollationSettingC1ERKiP14CHBSqlDatabasePK16CHBDmsCollationsS1_=0x08317ec8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

extern const char alreadyClosing[] __asm__("s_09486ce0");
extern const char fileName[] __asm__("s_09486cc4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { DMS_STATUS_BLOCKED = 2 };
enum { SQL_NO_BACKUP = 65 };
enum { DATABASE_STATE_IDLE = 3 };

void CHBDmsSqlServiceImpl::cancelBackup()
{
    if (m_backup) {
        m_backup->cancel();
        ((CHBDmsAdministrationStub *)this)->sendBackupResult(CHBDmsStatus(SQL_ABORTED));
    } else {
        ((CHBDmsAdministrationStub *)this)->sendBackupResult(CHBDmsStatus(SQL_NO_BACKUP));
    }
}

void CHBDmsSqlServiceImpl::startDiagnosis(const int &mode)
{
    if (m_isShutdown) {
        ((CHBDmsAdministrationStub *)this)->sendDiagnosisStarted(DMS_STATUS_BLOCKED);
    } else {
        m_isDiagnosis = 1;
        m_isBatch = mode;
        m_stateMachine.startDiagnosis();
    }
}

void CHBDmsSqlServiceImpl::stopDiagnosis()
{
    if (!m_isDiagnosis) {
        CHBDmsAdministrationStub *stub = this;
        stub->sendDiagnosisStopped(stub->status());
    } else {
        m_isDiagnosis = 0;
        m_stateMachine.stopDiagnosis();
    }
}

void CHBDmsSqlServiceImpl::beginShutdown(const int &mode)
{
    m_isBatch = mode;
    m_isShutdown = 1;
    CHBDmsAdministrationStub *stub = this;
    stub->sendStatus(DMS_STATUS_BLOCKED);
    if (m_isOpen)
        m_database->setState(1);
    if (m_worker) {
        m_worker->stop();
        m_backup = 0;
    }
    if (!m_isOpen || m_database->state() != DATABASE_STATE_IDLE)
        m_stateMachine.shutdown();
}

void CHBDmsSqlServiceImpl::requestDiagnosis()
{
    CHBSqlResult result = state();
    if (!result.isOk())
        CHBDmsAdministrationStub::sendDiagnosisResult(CHBDmsStatus(result.m_code), CHBString(alreadyClosing));
    else
        CHBDmsAdministrationStub::sendDiagnosisResult(m_shutdownResult, m_shutdownText);
}

void CHBDmsSqlServiceImpl::setCollationKeyLevel(const int &level)
{
    if (m_isOpen && !m_isClosing && m_configuration) {
        int request = m_request = CHBDmsAdministrationStub::newRequest();
        startJob(new CHBSqlJobChangeCollationSetting(request, m_database, m_configuration->collations(), level));
    }
}

void CHBDmsSqlServiceImpl::setLocale(const CHBString &locale, const CHBString &variant)
{
    if (m_isOpen && !m_isClosing) {
        if (m_configuration) {
            int request = m_request = CHBDmsAdministrationStub::newRequest();
            startJob(new CHBSqlJobChangeCollationSetting(request, m_database, m_configuration->collations(),
                                                         locale, variant));
        }
    } else {
        CHBDmsAdministrationStub *stub = this;
        stub->sendLocaleResult(CHBDmsStatus(SQL_DATABASE_NOT_OPEN));
    }
}

void CHBDmsSqlServiceImpl::startProfile(const int &setting, const CHBString &name, const unsigned &threshold)
{
    if (m_isOpen && !m_isClosing) {
        if (!m_profileOutput)
            m_profileOutput = new CHBDmsProfileOutput(setting, name, threshold);
        startJob(new CHBSqlJobTrace(m_database, m_profileOutput, 0));
    }
}

void CHBDmsSqlServiceImpl::stopProfile()
{
    if (m_isOpen && !m_isClosing) {
        delete m_profileOutput;
        m_profileOutput = 0;
        startJob(new CHBSqlJobTrace(m_database, 0));
    }
}

void CHBDmsSqlServiceImpl::startTrace(const int &setting, const CHBString &name)
{
    if (m_isOpen && !m_isClosing) {
        if (!m_traceOutput) {
            m_traceOutput = new CHBDmsTraceOutput(setting, name);
        } else {
            m_traceOutput->m_setting = setting;
            m_traceOutput->m_name = name;
        }
        startJob(new CHBSqlJobTrace(m_database, m_traceOutput, 1));
    }
}

void CHBDmsSqlServiceImpl::stopTrace()
{
    if (m_isOpen && !m_isClosing) {
        delete m_traceOutput;
        m_traceOutput = 0;
        startJob(new CHBSqlJobTrace(m_database, 1));
    }
}

void CHBDmsSqlServiceImpl::requestBackup()
{
    int request = CHBDmsAdministrationStub::newRequest();
    if (!m_isOpen || m_isClosing)
        hbAssertFailed(318, fileName);
    else
        startJob(new CHBSqlJobBackup(request, DMS_EVENT_DATABASE_JOB, m_database));
}

void CHBDmsSqlServiceImpl::requestMetadata(const CHBString &name)
{
    m_text = name;
    if (m_isOpen && !m_isClosing) {
        m_request = CHBDmsAdministrationStub::newRequest();
        startJob(new CHBSqlJobGetMetadata(m_request, 0, m_database));
    } else {
        CHBDmsAdministrationStub *stub = this;
        stub->sendMetadata(name, 0, CHBDmsStatus(SQL_DATABASE_NOT_OPEN));
    }
}
