/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CQdbJobC2EP10CMmeConfigi=0x083eb0dc _ZN13CQdbJobBackupC1EP10CMmeConfigii=0x083ea7e0 _ZN13CQdbJobBackupC1EP10CMmeConfigib=0x083ea87c _ZTV13CQdbJobBackup=0x09500058 _ZN15CQdbBackupEventC1Eii=0x083ea698 _ZN15CQdbBackupEventD1Ev=0x083ea6c8 */
#include "CQdbJob.h"

extern const CHBTraceInfo traceBackup __asm__("d_09cdab10");
extern const char sIds[] __asm__("s_095000ac");
extern const char sCannotDisconnect[] __asm__("s_095000d8");
extern const char sCancelBackup[] __asm__("s_0950010c");
extern const char sCannotConnectReason[] __asm__("s_09500130");
extern const char sCancelled[] __asm__("s_09500160");
extern const char sCannotCancel[] __asm__("s_09500194");
extern const char sBackup[] __asm__("s_095001cc");
extern const char sBackupCancelled[] __asm__("s_095001e8");
extern const char sCannotConnect[] __asm__("s_09500214");
extern const char sBackupMade[] __asm__("s_09500240");
extern const char sBackupFailed[] __asm__("s_09500264");

static __inline__ unsigned __attribute__((__unused__))
_smp_cmpxchg(volatile unsigned *__dst, unsigned __cmp, unsigned __src)
{
    unsigned __res;
    __asm__ __volatile__(
        "mov	%2,r0;"
        "mov	%3,r5;"
        "mov	%1,r4;"
        "trapa	#0xff;"
        "mov	r0,%0;"
        : "=&r" (__res)
        : "r" (__dst), "r" (__cmp), "r" (__src)
        : "r0", "r4", "r5", "cc", "memory");
    return __res;
}

CQdbJobBackup::CQdbJobBackup(CMmeConfig *config, int session, int database)
    : CQdbJob(config, session), m_id(sLastId), m_abort(0), m_database(database), m_result(5)
{
    CHBTrace trace(&traceBackup);
    addAtomic(&m_id, 1);
    addAtomic(&sLastId, 1);
    trace.info(sIds, m_id, sLastId, sLastIdOnCancel);
}

CQdbJobBackup::CQdbJobBackup(CMmeConfig *config, int session, bool abort)
    : CQdbJob(config, session), m_id(sLastId), m_abort(1), m_database(DATABASE_ALL), m_result(7)
{
    CHBTrace trace(&traceBackup);
    addAtomic(&m_id, 1);
    addAtomic(&sLastId, 1);
    _smp_cmpxchg(&sLastIdOnCancel, sLastIdOnCancel, m_id);
    trace.info(sIds, m_id, sLastId, sLastIdOnCancel);
}

void CQdbJobBackup::onCancel()
{
    CHBJob::onCancel();
    _smp_cmpxchg(&sLastIdOnCancel, sLastIdOnCancel, sLastId);
}

void CQdbJobBackup::finish()
{
    CHBTrace trace(&traceBackup);
    CQdbBackupEvent event(m_result, m_session);
    event.send();
    if (m_qdb.disconnect())
        trace.error(sCannotDisconnect, m_qdb.path().c_str(), m_qdb.errorMessage().c_str());
}

int CQdbJobBackup::cancelBackup()
{
    CHBTrace trace(&traceBackup);
    trace.info(sCancelBackup, m_id);
    do {
        if (!sRunning) {
            m_result = 1;
            break;
        }
        CHBString path;
        path = databasePath(m_database);
        if (emptyPath == path) {
            m_result = 7;
            break;
        }
        m_qdb.setPath(path);
        if (m_qdb.connect(1)) {
            trace.error(sCannotConnectReason, m_id, m_qdb.path().c_str(), m_qdb.errorMessage().c_str());
            m_result = 7;
            break;
        }
        if (!m_qdb.cancelBackup()) {
            m_result = 1;
            trace.info(sCancelled, m_id);
        } else {
            m_result = 6;
            trace.error(sCannotCancel, m_id, m_qdb.errorMessage().c_str());
        }
    } while (0);
    finish();
    return 1;
}

int CQdbJobBackup::backup()
{
    CHBTrace trace(&traceBackup);
    trace.info(sBackup, m_id, databaseName(m_database));
    for (;;) {
        if (m_id < sLastIdOnCancel) {
            trace.info(sBackupCancelled, m_id);
            m_result = 1;
            break;
        }
        CHBString path;
        path = databasePath(m_database);
        if (emptyPath == path) {
            m_result = 5;
            break;
        }
        m_qdb.setPath(path);
        if (m_qdb.connect(1)) {
            trace.error(sCannotConnect, m_id, m_qdb.path().c_str());
            m_result = 5;
            break;
        }
        if (m_id >= sLastIdOnCancel) {
            sRunning = this;
            int error = m_database == DATABASE_LIBRARY ? m_qdb.backup(2) : m_qdb.backup(0);
            sRunning = 0;
            if (!error) {
                m_result = 0;
                trace.info(sBackupMade, m_id);
            } else {
                m_result = 4;
                trace.error(sBackupFailed, m_id, m_qdb.errorMessage().c_str());
            }
        } else {
            trace.info(sBackupCancelled, m_id);
            m_result = 1;
        }
        break;
    }
    finish();
    return 1;
}
