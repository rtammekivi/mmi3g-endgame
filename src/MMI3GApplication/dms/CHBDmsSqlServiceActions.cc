/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _Znwj=0x0807e738 */
#include "CHBDmsSqlServiceImpl.h"
#include "CHBDmsSqlServiceJobs.h"

enum { DMS_STATUS_OPERATIONAL = 1, DMS_STATUS_BLOCKED = 2, DMS_STATUS_SHUTDOWN = 3 };

void CHBDmsSqlServiceImpl::enterShutdown()
{
    CHBDmsAdministrationStub *stub = this;
    stub->sendDiagnosisStarted(DMS_STATUS_SHUTDOWN);
}

void CHBDmsSqlServiceImpl::enterOperational()
{
    CHBDmsAdministrationStub *stub = this;
    stub->sendDiagnosisStarted(DMS_STATUS_OPERATIONAL);
    notifyOperational();
}

void CHBDmsSqlServiceImpl::leaveDiagnosis()
{
    CHBDmsAdministrationStub *stub = this;
    stub->sendDiagnosisLeft(DMS_STATUS_BLOCKED);
}

void CHBDmsSqlServiceImpl::notifyDiagnosis()
{
    if (m_isBatch == 1 && m_worker) {
        m_worker->stop();
        m_backup = 0;
    }
    CHBDmsStringList none;
    startJob(new CHBSqlJobNotifyTables(1, none, 0, DMS_EVENT_BATCH));
}
