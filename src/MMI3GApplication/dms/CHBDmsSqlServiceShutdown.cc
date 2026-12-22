/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBDmsSqlServiceImpl.h"

extern const char noText[] __asm__("d_09487014");
extern const char alreadyClosing[] __asm__("s_09486ce0");

void CHBDmsSqlServiceImpl::closeForDiagnosis()
{
    if (m_configuration && m_configuration->databases()->count() > 0)
        closeDatabases(DMS_EVENT_DIAGNOSIS);
}

void CHBDmsSqlServiceImpl::shutdown()
{
    m_shutdownResult.set(SQL_OK);
    m_shutdownText = noText;
    CHBSqlResult result = state();
    if (result.m_code) {
        ((CHBDmsAdministrationStub *)this)->sendShutdownResult(CHBDmsStatus(result.m_code), CHBString(alreadyClosing));
    } else {
        m_shutdownRequest = CHBDmsAdministrationStub::newRequest();
        closeDatabases(DMS_EVENT_SHUTDOWN);
    }
}
