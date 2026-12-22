/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBDmsJobMapD1Ev=0x08309cf4 _ZN13CDmsStatementD1Ev=0x083078fc _ZN13CHBDmsSqlStubD2Ev=0x0832d0dc _ZN14CHBDmsTableMapD1Ev=0x0830c460 _ZN16CHBDmsSourceListD1Ev=0x08307a04 _ZN16CHBDmsSourceStubD2Ev=0x08330120 _ZN16CHBDmsSqlActionsD2Ev=0x08316688 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN18CHBDmsListenerListD1Ev=0x0830c490 _ZN19CHBDmsSqlJobHandlerILi0EED2Ev=0x08309008 _ZN19CHBDmsSqlJobHandlerILi10EED2Ev=0x08309148 _ZN19CHBDmsSqlJobHandlerILi11EED2Ev=0x08309168 _ZN19CHBDmsSqlJobHandlerILi12EED2Ev=0x08309188 _ZN19CHBDmsSqlJobHandlerILi13EED2Ev=0x083091a8 _ZN19CHBDmsSqlJobHandlerILi14EED2Ev=0x083091c8 _ZN19CHBDmsSqlJobHandlerILi15EED2Ev=0x083091e8 _ZN19CHBDmsSqlJobHandlerILi16EED2Ev=0x08309208 _ZN19CHBDmsSqlJobHandlerILi1EED2Ev=0x08309028 _ZN19CHBDmsSqlJobHandlerILi2EED2Ev=0x08309048 _ZN19CHBDmsSqlJobHandlerILi3EED2Ev=0x08309068 _ZN19CHBDmsSqlJobHandlerILi4EED2Ev=0x08309088 _ZN19CHBDmsSqlJobHandlerILi5EED2Ev=0x083090a8 _ZN19CHBDmsSqlJobHandlerILi6EED2Ev=0x083090c8 _ZN19CHBDmsSqlJobHandlerILi7EED2Ev=0x083090e8 _ZN19CHBDmsSqlJobHandlerILi8EED2Ev=0x08309108 _ZN19CHBDmsSqlJobHandlerILi9EED2Ev=0x08309128 _ZN20CHBDmsSqlServiceImplD0Ev=0x0830c5f4 _ZN20CHBDmsSqlServiceImplD1Ev=0x0830cb38 _ZN20CHBDmsSqlServiceImplD2Ev=0x0830cf28 _ZN21CHBDmsSqlStateMachineD1Ev=0x08316710 _ZN24CHBDmsAdministrationStubD2Ev=0x0832e86c _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CHBObjectD2Ev=0x080753b4 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBThreadD1Ev=0x08c779a4 _ZTV20CHBDmsSqlServiceImpl=0x09486760 _ZdlPv=0x0807e414 */
#include "CHBDmsSqlServiceImpl.h"

void operator delete(void *object);

CHBDmsSqlServiceImpl::~CHBDmsSqlServiceImpl()
{
    if (m_worker) {
        m_worker->stop();
        m_backup = 0;
        m_worker->join();
        delete m_worker;
        m_worker = 0;
    }
    if (m_isEnabled && m_configuration)
        delete m_configuration;
    m_configuration = 0;
    if (m_database) {
        delete m_database;
        m_database = 0;
    }
    delete m_traceOutput;
    m_traceOutput = 0;
    delete m_profileOutput;
    m_profileOutput = 0;
}
