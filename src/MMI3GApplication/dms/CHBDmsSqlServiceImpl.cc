/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN13CHBDmsSqlStubC2Ev=0x0832d09c _ZN16CHBDmsSourceStubC2Ev=0x083300e0 _ZN24CHBDmsAdministrationStubC2Ev=0x0832e838 _ZN9CHBObjectC2Ev=0x08075388 _ZN16CHBDmsSqlActionsC2Ev=0x08316670 _ZN21CHBDmsSqlStateMachineC1ER16CHBDmsSqlActions=0x083166d4 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsSourceListC1Ei=0x08309998 _ZN14CHBDmsTableMapC1Ei=0x0830d35c _ZN18CHBDmsListenerListC1Ei=0x0830d444 _ZN12CHBDmsJobMapC1Ei=0x0830d51c _ZN13CDmsStatementC1Ei=0x08309a28 _ZN9CHBThreadC1EPKci=0x08c77d14 _ZTV20CHBDmsSqlServiceImpl=0x09486760 _ZN20CHBDmsSqlServiceImplC1EP30CHBDmsSqlConfigurationProvider=0x08314538 _ZN20CHBDmsSqlServiceImplC1EP22CHBDmsSqlConfiguration=0x08314aa8 _ZN19CHBDmsSqlJobHandlerILi0EEC2Ev=0x08309228 _ZN19CHBDmsSqlJobHandlerILi1EEC2Ev=0x0830924c _ZN19CHBDmsSqlJobHandlerILi2EEC2Ev=0x08309270 _ZN19CHBDmsSqlJobHandlerILi3EEC2Ev=0x08309294 _ZN19CHBDmsSqlJobHandlerILi4EEC2Ev=0x083092b8 _ZN19CHBDmsSqlJobHandlerILi5EEC2Ev=0x083092dc _ZN19CHBDmsSqlJobHandlerILi6EEC2Ev=0x08309300 _ZN19CHBDmsSqlJobHandlerILi7EEC2Ev=0x08309324 _ZN19CHBDmsSqlJobHandlerILi8EEC2Ev=0x08309348 _ZN19CHBDmsSqlJobHandlerILi9EEC2Ev=0x0830936c _ZN19CHBDmsSqlJobHandlerILi10EEC2Ev=0x08309390 _ZN19CHBDmsSqlJobHandlerILi11EEC2Ev=0x083093b4 _ZN19CHBDmsSqlJobHandlerILi12EEC2Ev=0x083093d8 _ZN19CHBDmsSqlJobHandlerILi13EEC2Ev=0x083093fc _ZN19CHBDmsSqlJobHandlerILi14EEC2Ev=0x08309420 _ZN19CHBDmsSqlJobHandlerILi15EEC2Ev=0x08309444 _ZN19CHBDmsSqlJobHandlerILi16EEC2Ev=0x08309468 _ZN19CHBDmsSqlJobHandlerILi4EE6attachEv=0x08305df0 _ZN19CHBDmsSqlJobHandlerILi5EE6attachEv=0x08305e0c _ZN19CHBDmsSqlJobHandlerILi6EE6attachEv=0x08305e28 _ZN19CHBDmsSqlJobHandlerILi0EE6attachEv=0x08305e44 _ZN19CHBDmsSqlJobHandlerILi7EE6attachEv=0x08305e60 _ZN19CHBDmsSqlJobHandlerILi8EE6attachEv=0x08305e7c _ZN19CHBDmsSqlJobHandlerILi9EE6attachEv=0x08305e98 _ZN19CHBDmsSqlJobHandlerILi1EE6attachEv=0x08305eb4 _ZN19CHBDmsSqlJobHandlerILi2EE6attachEv=0x08305ed0 _ZN19CHBDmsSqlJobHandlerILi11EE6attachEv=0x08305eec _ZN19CHBDmsSqlJobHandlerILi3EE6attachEv=0x08305f08 _ZN19CHBDmsSqlJobHandlerILi10EE6attachEv=0x08305f24 _ZN19CHBDmsSqlJobHandlerILi12EE6attachEv=0x08305f40 _ZN19CHBDmsSqlJobHandlerILi13EE6attachEv=0x08305f5c _ZN19CHBDmsSqlJobHandlerILi14EE6attachEv=0x08305f78 _ZN19CHBDmsSqlJobHandlerILi15EE6attachEv=0x08305f94 _ZN19CHBDmsSqlJobHandlerILi16EE6attachEv=0x08305fb0 */
#include "CHBDmsSqlServiceImpl.h"

extern const char noText[] __asm__("d_09487014");
extern const char workerName[] __asm__("s_09486e58");

CHBDmsSqlServiceImpl::CHBDmsSqlServiceImpl(CHBDmsSqlConfigurationProvider *const provider)
    : CHBDmsSqlStub(), m_options(), m_arguments(1), m_isShutdown(0), m_isDiagnosis(0), m_request(initialRequest()),
      m_worker(0), m_database(0), m_id(DMS_EVENT_DATABASE_JOB), m_batch(0), m_stateMachine(*this), m_sources(5),
      m_files(5), m_position(-1), m_changedTables(10), m_nextListener(3), m_listeners(10), m_text(noText),
      m_maximumSize(3117456), m_isOpen(0), m_isClosing(0), m_isBatch(0), m_tables(10), m_batchJobs(0),
      m_batchErrors(0), m_shutdownResult(SQL_OK), m_shutdownJobs(0), m_shutdownRequest(0), m_openQueries(0),
      m_queries(0), m_queryTables(5), m_1056(0), m_jobs(10)
{
    if (provider->isEnabled()) {
        m_configuration = provider->current();
        m_isEnabled = 1;
        m_worker = new CHBThread(workerName, 1);
        CHBDmsSqlJobHandler<4>::attach();
        CHBDmsSqlJobHandler<5>::attach();
        CHBDmsSqlJobHandler<6>::attach();
        CHBDmsSqlJobHandler<0>::attach();
        CHBDmsSqlJobHandler<7>::attach();
        CHBDmsSqlJobHandler<8>::attach();
        CHBDmsSqlJobHandler<9>::attach();
        CHBDmsSqlJobHandler<1>::attach();
        CHBDmsSqlJobHandler<2>::attach();
        CHBDmsSqlJobHandler<11>::attach();
        CHBDmsSqlJobHandler<3>::attach();
        CHBDmsSqlJobHandler<10>::attach();
        CHBDmsSqlJobHandler<12>::attach();
        CHBDmsSqlJobHandler<13>::attach();
        CHBDmsSqlJobHandler<14>::attach();
        CHBDmsSqlJobHandler<15>::attach();
        CHBDmsSqlJobHandler<16>::attach();
        m_stateMachine.start();
        if (m_configuration)
            setConfiguration(m_configuration, 0);
        else
            m_stateMachine.initialized();
    }
}

CHBDmsSqlServiceImpl::CHBDmsSqlServiceImpl(CHBDmsSqlConfiguration *configuration)
    : CHBDmsSqlStub(), m_options(), m_arguments(1), m_isShutdown(0), m_isDiagnosis(0), m_request(initialRequest()),
      m_worker(0), m_configuration(configuration), m_database(0), m_id(DMS_EVENT_DATABASE_JOB), m_batch(0),
      m_stateMachine(*this), m_sources(5), m_files(5), m_position(-1), m_changedTables(10), m_nextListener(3),
      m_listeners(10), m_text(noText), m_maximumSize(3117456), m_isOpen(0), m_isClosing(0), m_isBatch(0),
      m_isEnabled(1), m_tables(10), m_batchJobs(0), m_batchErrors(0), m_shutdownResult(SQL_OK), m_shutdownJobs(0),
      m_shutdownRequest(0), m_openQueries(0), m_queries(0), m_queryTables(0), m_1056(0), m_jobs(10)
{
    m_worker = new CHBThread(workerName, 1);
    CHBDmsSqlJobHandler<4>::attach();
    CHBDmsSqlJobHandler<5>::attach();
    CHBDmsSqlJobHandler<6>::attach();
    CHBDmsSqlJobHandler<0>::attach();
    CHBDmsSqlJobHandler<7>::attach();
    CHBDmsSqlJobHandler<8>::attach();
    CHBDmsSqlJobHandler<9>::attach();
    CHBDmsSqlJobHandler<1>::attach();
    CHBDmsSqlJobHandler<2>::attach();
    CHBDmsSqlJobHandler<11>::attach();
    CHBDmsSqlJobHandler<3>::attach();
    CHBDmsSqlJobHandler<10>::attach();
    CHBDmsSqlJobHandler<12>::attach();
    CHBDmsSqlJobHandler<13>::attach();
    CHBDmsSqlJobHandler<14>::attach();
    CHBDmsSqlJobHandler<15>::attach();
    CHBDmsSqlJobHandler<16>::attach();
    m_stateMachine.start();
    if (m_configuration)
        setConfiguration(m_configuration, 0);
    else
        m_stateMachine.initialized();
}
