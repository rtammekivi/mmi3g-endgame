/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 __get_errno_ptr=0x0804acc0 _ZN8CGQdbApiD0Ev=0x08f94738 _ZN8CGQdbApiD1Ev=0x08f94788 _ZTV8CGQdbApi=0x099427b4 _ZN10CGQdbResD0D0Ev=0x08f94df8 _ZTV10CGQdbResD0=0x099427c4 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceQdbMgmt __asm__("d_09d775d0");
extern const CHBTraceInfo traceQdbBackup __asm__("d_09d775c4");
extern const CHBTraceInfo traceQdbCollation __asm__("d_09d775b8");
extern const CHBTraceInfo traceQdbQuery __asm__("d_09d775ac");

extern const CHBString emptyString __asm__("d_09a6b4c0");
extern const char msgQdbNotConnErr[] __asm__("s_0994281c");
extern const char msgQdbNotConn[] __asm__("s_09942850");
extern const char msgQdbDisconnFail[] __asm__("s_099428f4");
extern const char msgQdbDisconnOk[] __asm__("s_0994292c");
extern const char scAttachedDb[] __asm__("s_09942a20");
extern const char scAttachCfg[] __asm__("s_09942a2c");
extern const char scNoAttached[] __asm__("s_09942a3c");
extern const char scUnknown[] __asm__("s_09942a4c");
extern const char nameQdbBackup[] __asm__("s_09942a60");
extern const char msgQdbBackupFail[] __asm__("s_09942a6c");
extern const char msgQdbBackupOk[] __asm__("s_09942aa0");
extern const char nameQdbBkcancel[] __asm__("s_09942ac4");
extern const char msgQdbBkcancelFail[] __asm__("s_09942ad4");
extern const char msgQdbBkcancelOk[] __asm__("s_09942b08");
extern const char nameQdbCollation[] __asm__("s_09942b34");
extern const char msgQdbCollationFail[] __asm__("s_09942b44");
extern const char strTrue[] __asm__("s_09942b78");
extern const char strFalse[] __asm__("s_09942b80");
extern const char msgQdbCollationOk[] __asm__("s_09942b88");
extern const char nameQdbTx[] __asm__("s_09942bb4");
extern const char msgQdbTxFail[] __asm__("s_09942bc4");
extern const char msgQdbTxOk[] __asm__("s_09942bf8");
extern const char nameQdbQuery[] __asm__("s_09942c1c");
extern const char msgQdbQueryFail[] __asm__("s_09942c28");
extern const char msgQdbQueryOk[] __asm__("s_09942c58");
extern const char cmNonBlocking[] __asm__("s_099427d8");
extern const char cmDefaultShare[] __asm__("s_099427e8");
extern const char cmAsync[] __asm__("s_099427f8");
extern const char cmUnknown[] __asm__("s_09942808");
extern const char msgQdbNullName[] __asm__("s_09942954");
extern const char msgQdbConnFail[] __asm__("s_09942990");
extern const char msgQdbConnOk[] __asm__("s_099429c4");
extern const char msgQdbDataSrcFail[] __asm__("s_099429ec");
extern const char tiQdbMgmt[] __asm__("s_09942cfc");
extern const char tiQdbBackup[] __asm__("s_09942d2c");
extern const char tiQdbCollation[] __asm__("s_09942d58");
extern const char tiQdbAccess[] __asm__("s_09942d88");

extern "C" int *__get_errno_ptr() __attribute__((const));

struct qdb_hdl_t;
struct qdb_result_t;
const char *qdb_geterrmsg(qdb_hdl_t *hdl) __asm__("FUN_089f1ce0");
qdb_hdl_t *qdb_connect(const char *name, int flags) __asm__("FUN_089f19e0");
int qdb_data_source(qdb_hdl_t *hdl, char *buf, int size) __asm__("FUN_089f3540");
int qdb_disconnect(qdb_hdl_t *hdl) __asm__("FUN_089f1b60");
int qdb_backup(qdb_hdl_t *hdl, int scope) __asm__("FUN_089f3080");
int qdb_bkcancel(qdb_hdl_t *hdl, int *n) __asm__("FUN_089f3140");
int qdb_collation(qdb_hdl_t *hdl, void *a, int b, int c) __asm__("FUN_089f33c0");
int qdb_transaction(qdb_hdl_t *hdl, int a, int b) __asm__("FUN_089f32e0");
qdb_result_t *qdb_query(qdb_hdl_t *hdl, int a, const char *sql) __asm__("FUN_089f3880");
int qdb_freeresult(qdb_result_t *res) __asm__("FUN_089f2ba0");
int qdb_cell_type(qdb_result_t *res, int r, int c) __asm__("FUN_089f2400");
unsigned long long *qdb_cell(qdb_result_t *res, int r, int c) __asm__("FUN_089f2480");

const char *connectionModeName(int mode) __asm__("FUN_08f945b0");
const char *backupScopeName(int scope) __asm__("FUN_08f9491c");
void qdbStaticInit(int initialize, int priority) __asm__("FUN_08f94ef4");
void hbTraceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void hbTraceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

static inline int toFlag(int v)
{
    int r;
    if (v)
        r = 1;
    else
        r = 0;
    return r;
}

class CGQdbResD0 {
public:
    virtual ~CGQdbResD0();
    int cellType(int r, int c) __asm__("FUN_08f94e44");
    int getInt64(int r, int c, unsigned long long *out) __asm__("FUN_08f94ea8");

    qdb_result_t *m_res;
};

CGQdbResD0::~CGQdbResD0()
{
    if (m_res)
        qdb_freeresult(m_res);
}

int CGQdbResD0::cellType(int r, int c)
{
    switch (qdb_cell_type(m_res, r, c)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 5:
        return 5;
    case 6:
        return 6;
    default:
        return 0;
    }
}

int CGQdbResD0::getInt64(int r, int c, unsigned long long *out)
{
    if (cellType(r, c) != 1)
        return 0;
    *out = *qdb_cell(m_res, r, c);
    return 1;
}

class CGQdbApi {
public:
    virtual ~CGQdbApi();
    CHBString getErrMsg() __asm__("FUN_08f945f0");
    int disconnect() __asm__("FUN_08f94674");
    int connect(int mode) __asm__("FUN_08f947d0");
    int backup(int scope) __asm__("FUN_08f9495c");
    int bkcancel() __asm__("FUN_08f94a44");
    int collation(void *a, int b, int reindex) __asm__("FUN_08f94b0c");
    int transaction(int a, int b) __asm__("FUN_08f94c0c");
    int query(const char *sql, CGQdbResD0 &res, int flags) __asm__("FUN_08f94cd8");

    CHBString m_name;
    CHBString m_8;
    qdb_hdl_t *m_hdl;
    int m_connected;
};

CGQdbApi::~CGQdbApi()
{
    if (m_connected)
        disconnect();
    m_hdl = 0;
}

CHBString CGQdbApi::getErrMsg()
{
    CHBTrace trace(&traceQdbMgmt);
    if (!m_connected) {
        trace.warning(msgQdbNotConnErr);
        return emptyString;
    }
    return CHBString(qdb_geterrmsg(m_hdl));
}

int CGQdbApi::disconnect()
{
    CHBTrace trace(&traceQdbMgmt);
    if (!m_connected)
        return 0;
    if (qdb_disconnect(m_hdl) == -1) {
        trace.error(msgQdbDisconnFail, m_name.c_str(), *__get_errno_ptr(), getErrMsg().c_str());
        return 1;
    }
    trace.info(msgQdbDisconnOk, m_name.c_str());
    m_connected = 0;
    return 0;
}

const char *backupScopeName(int scope)
{
    switch (scope) {
    case 0:
        return scAttachCfg;
    case 1:
        return scAttachedDb;
    case 2:
        return scNoAttached;
    default:
        return scUnknown;
    }
}

int CGQdbApi::backup(int scope)
{
    CHBTrace trace(&traceQdbBackup);
    if (!m_connected) {
        trace.warning(msgQdbNotConn, nameQdbBackup);
        return 2;
    }
    if (qdb_backup(m_hdl, scope) == -1) {
        trace.error(msgQdbBackupFail, backupScopeName(scope), *__get_errno_ptr(), getErrMsg().c_str());
        return 1;
    }
    trace.info(msgQdbBackupOk, backupScopeName(scope));
    return 0;
}

int CGQdbApi::bkcancel()
{
    CHBTrace trace(&traceQdbBackup);
    if (!m_connected) {
        trace.warning(msgQdbNotConn, nameQdbBkcancel);
        return 2;
    }
    int n;
    if (qdb_bkcancel(m_hdl, &n) == -1) {
        CHBString err = getErrMsg();
        trace.error(msgQdbBkcancelFail, *__get_errno_ptr(), err.c_str());
        return 1;
    }
    trace.info(msgQdbBkcancelOk, n);
    return 0;
}

int CGQdbApi::collation(void *a, int b, int reindex)
{
    CHBTrace trace(&traceQdbCollation);
    if (!m_connected) {
        trace.warning(msgQdbNotConn, nameQdbCollation);
        return 2;
    }
    if ((a == 0 || b == 0) != 0)
        return 4;
    if (qdb_collation(m_hdl, a, b, toFlag(reindex)) == -1) {
        CHBString err = getErrMsg();
        trace.error(msgQdbCollationFail, *__get_errno_ptr(), err.c_str());
        return 1;
    }
    trace.info(msgQdbCollationOk, reindex ? strTrue : strFalse);
    return 0;
}

int CGQdbApi::transaction(int a, int b)
{
    CHBTrace trace(&traceQdbQuery);
    if (!m_connected) {
        trace.warning(msgQdbNotConn, nameQdbTx);
        return 2;
    }
    if (qdb_transaction(m_hdl, a, b) == -1) {
        CHBString err = getErrMsg();
        trace.error(msgQdbTxFail, *__get_errno_ptr(), err.c_str());
        return 1;
    }
    trace.info(msgQdbTxOk);
    return 0;
}

int CGQdbApi::query(const char *sql, CGQdbResD0 &res, int flags)
{
    CHBTrace trace(&traceQdbQuery);
    if (!m_connected) {
        trace.warning(msgQdbNotConn, nameQdbQuery);
        return 2;
    }
    qdb_result_t *r = qdb_query(m_hdl, flags, sql);
    if (!r) {
        CHBString err = getErrMsg();
        trace.error(msgQdbQueryFail, *__get_errno_ptr(), err.c_str());
        return 1;
    }
    trace.info(msgQdbQueryOk, sql);
    res.m_res = r;
    return 0;
}

const char *connectionModeName(int mode)
{
    switch (mode) {
    case 1:
        return cmDefaultShare;
    case 2:
        return cmNonBlocking;
    case 4:
        return cmAsync;
    default:
        return cmUnknown;
    }
}

int CGQdbApi::connect(int mode)
{
    CHBTrace trace(&traceQdbMgmt);
    if (m_connected)
        return 0;
    if (m_name.isEmpty()) {
        trace.error(msgQdbNullName);
        return 3;
    }
    m_hdl = qdb_connect(m_name.c_str(), mode);
    if (!m_hdl) {
        do {
            trace.error(msgQdbConnFail, m_name.c_str(), connectionModeName(mode), *__get_errno_ptr());
        } while (0);
        return 1;
    }
    trace.info(msgQdbConnOk, m_name.c_str(), connectionModeName(mode));
    m_connected = 1;
    char buf[1024];
    if (qdb_data_source(m_hdl, buf, 1024) == -1) {
        CHBString err = getErrMsg();
        trace.error(msgQdbDataSrcFail, *__get_errno_ptr(), err.c_str());
    } else if (m_8.isEmpty()) {
        m_8.append(buf);
    }
    return 0;
}

void qdbStaticInit(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        hbTraceInfoInit(&traceQdbMgmt, tiQdbMgmt);
    if (int c = g)
        hbTraceInfoInit(&traceQdbBackup, tiQdbBackup);
    if (int c = g)
        hbTraceInfoInit(&traceQdbCollation, tiQdbCollation);
    if (int c = g)
        hbTraceInfoInit(&traceQdbQuery, tiQdbAccess);
    g = priority == k && initialize == 0;
    if (int c = g)
        hbTraceInfoFini(&traceQdbQuery);
    if (int c = g)
        hbTraceInfoFini(&traceQdbCollation);
    if (int c = g)
        hbTraceInfoFini(&traceQdbBackup);
    if (int c = g)
        hbTraceInfoFini(&traceQdbMgmt);
}
