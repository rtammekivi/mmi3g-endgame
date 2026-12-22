/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN15CHBSqlRecordset4nextEv=0x083235a0 _ZN12CHBSqlResultC1El=0x08323518 fopen=0x0804b778 fclose=0x0804b98c open=0x0804cc5c _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CHBSqlDatabase=0x09488cd0 _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlDatabaseC2EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x083261e0 _ZN14CHBSqlDatabaseD0Ev=0x08325110 _ZN14CHBSqlDatabaseD1Ev=0x083251b4 _ZN14CHBSqlDatabaseD2Ev=0x08325250 _ZN14CHBSqlDatabase9checkFileEPKcR9CHBString=0x08325fd4 _ZN14CHBSqlDatabase14checkIntegrityER9CHBString=0x08324df0 _ZN14CHBSqlDatabase4openEv=0x08325bfc _ZN14CHBSqlDatabase5closeEv=0x083250a0 _ZN14CHBSqlDatabase13executeDirectEPKcz=0x08324a54 _ZN14CHBSqlDatabase7prepareEPKcR15CHBSqlStatementPi=0x08325648 _ZN14CHBSqlDatabase10openHandleEv=0x08325eec _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN14CHBSqlSettingsC1ERKS_=0x0832448c _ZN15CHBSqlStatementC1EP12sqlite3_stmtP14CHBSqlDatabase=0x083239dc _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 remove=0x08049c04 _ZN14CHBSqlMetadataC1Eiii=0x0832445a */
#include "CHBSqlStatement.h"
#include "CHBSqlite.h"
#include "CHBTrace.h"

void *operator new(unsigned size) throw();
void *operator new[](unsigned size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbSleep(int milliseconds) __asm__("FUN_08080784");
extern "C" int remove(const char *path);
int hbUnlink(const char *path) __asm__("FUN_08331a1c");
int hbOpen(const char *path, int flags, int mode) __asm__("FUN_08331918");
int hbClose(int file) __asm__("FUN_0833192c");
int hbFileSize(const char *path) __asm__("FUN_08331a58");
int hbRead(int file, void *data, int size) __asm__("FUN_083319d0");
int hbWrite(int file, const void *data, int size) __asm__("FUN_08331940");
int hbWriteAll(int file, const void *data, int size) __asm__("FUN_08331954");
int *hbErrno() __asm__("FUN_0804acc0");

template <> CHBList<CHBString>::CHBList(int capacity);
template <> CHBList<CHBString>::~CHBList();
template <> CHBString &CHBList<CHBString>::operator[](int i);

static inline int isCorrupt(int code)
{
    return code == SQLITE_CORRUPT || code == SQLITE_NOTADB;
}

extern const char emptyText[] __asm__("d_09489144");
extern const char busyText[] __asm__("s_09488d14");
extern const char notOpenText[] __asm__("s_09488d70");
extern const char corruptText[] __asm__("s_09488d88");
extern const char findTable[] __asm__("s_09488dd8");
extern const char autoVacuum[] __asm__("s_09488e1c");
extern const char synchronous[] __asm__("s_09488e34");
extern const char pageSize[] __asm__("s_09488e4c");
extern const char cacheSize[] __asm__("s_09488e64");
extern const char caseSensitive[] __asm__("s_09488e7c");
extern const CHBTraceInfo busyTrace __asm__("d_09cd8c4c");
int compareCollated(void *context, int leftSize, const void *left, int rightSize, const void *right)
    __asm__("FUN_08324694");
int sqlite3BtreeGetPageSize(void *btree) __asm__("FUN_0804a198");
void *sqlite3BtreePager(void *btree) __asm__("FUN_08048d08");
int sqlite3PagerPagecount(void *pager) __asm__("FUN_0804cd04");
int sqlite3BtreeGetMeta(void *btree, int index, unsigned *value) __asm__("FUN_08049328");

struct sqlite3 {
    int m_count;
    struct Db {
        const char *m_name;
        void *m_btree;
    } *m_databases;
};

int CHBSqlDatabase::handleBusy(void *context, int calls)
{
    CHBTrace trace(&busyTrace);
    CHBSqlDatabase *database = (CHBSqlDatabase *)context;
    if (database) {
        trace.info(busyText, database->path().c_str(), calls);
        if (database->m_busyHandler)
            return database->m_busyHandler->busy(calls);
    }
    if (calls == 60)
        return 0;
    hbSleep(25);
    return 1;
}

int CHBSqlDatabase::errorCode() const
{
    int code = SQL_DATABASE_NOT_OPEN;
    if (isOpen())
        code = sqlite3_errcode(m_handle);
    else if (m_openError)
        code = m_openError;
    return code;
}

const char *CHBSqlDatabase::errorMessage() const
{
    const char *message = notOpenText;
    if (isOpen())
        message = sqlite3_errmsg(m_handle);
    else if (m_openError)
        message = corruptText;
    return message;
}

bool CHBSqlDatabase::getMetadata(CHBSqlMetadata &metadata)
{
    bool ok = false;
    if (isOpen()) {
        void *btree = m_handle->m_databases->m_btree;
        if (btree) {
            int size = sqlite3BtreeGetPageSize(btree);
            int count = sqlite3PagerPagecount(sqlite3BtreePager(btree));
            unsigned freePages = 0;
            ok = sqlite3BtreeGetMeta(btree, 0, &freePages) == SQLITE_OK;
            if (ok)
                metadata = CHBSqlMetadata(size, count, freePages);
        }
    }
    return ok;
}

void CHBSqlDatabase::stopProfile()
{
    if (isOpen())
        sqlite3_profile(m_handle, 0, 0);
}

bool CHBSqlDatabase::createFunction(const char *name, void *context)
{
    if (isOpen() && sqlite3_create_collation(m_handle, name, 1, context, compareCollated) == SQLITE_OK) {
        m_hasCollation = 1;
        return true;
    }
    return false;
}

bool CHBSqlDatabase::executeDirect(const char *format, ...)
{
    bool ok = false;
    if (isOpen()) {
        va_list arguments;
        __builtin_va_start(arguments, format);
        char *sql = sqlite3_vmprintf(format, arguments);
        ok = sqlite3_exec(m_handle, sql, 0, 0, 0) == SQLITE_OK;
        sqlite3_free(sql);
        __builtin_va_end(arguments);
    }
    return ok;
}

long long CHBSqlDatabase::lastInsertId()
{
    if (isOpen())
        return sqlite3_last_insert_rowid(m_handle);
    return 0;
}

bool CHBSqlDatabase::tableExists(const char *name, int *exists)
{
    bool ok = false;
    CHBSqlStatement statement(this);
    if (prepare(findTable, statement, &m_empty) && statement.bind(1, name, 0, -1)) {
        CHBSqlRecordset recordset;
        if (statement.query(recordset)) {
            *exists = recordset.next();
            ok = true;
            if (!statement.finalize())
                ok = false;
        }
    }
    return ok;
}

bool CHBSqlDatabase::configure()
{
    int on = 1;
    int off = 0;
    bool ok = true;
    if (m_settings.autoVacuum())
        ok = executeDirect(autoVacuum);
    if (ok && m_settings.synchronous() != 3)
        ok = executeDirect(synchronous, m_settings.synchronous());
    if (ok && m_settings.pageSize() > 0)
        ok = executeDirect(pageSize, m_settings.pageSize());
    if (ok && m_settings.cacheSize() > 0)
        ok = executeDirect(cacheSize, m_settings.cacheSize());
    if (ok)
        ok = executeDirect(caseSensitive, m_settings.ignoreCase() ? on : off);
    return ok;
}

int CHBSqlDatabase::openHandle()
{
    sqlite3 *handle = 0;
    int code = sqlite3_open(m_file.c_str(), &handle);
    if (code != SQLITE_OK) {
        sqlite3_close(handle);
        handle = 0;
    }
    m_handle = handle;
    return code;
}

CHBSqlResult CHBSqlDatabase::close()
{
    long code = SQL_OK;
    if (isOpen()) {
        interrupt();
        code = sqlite3_close(m_handle);
        m_handle = 0;
    }
    if (!m_inMemory && m_checkHandle != -1)
        closeCheckFile(CHECK_FILE_CLOSED);
    return CHBSqlResult(code);
}

CHBSqlDatabase::CHBSqlDatabase(const char *file, const CHBString &name, const CHBSqlSettings &settings,
                               CHBSqlFunctions *functions, CHBSqlRecovery *recovery, int useBusyHandler, int makeBackup,
                               CHBSqlBusyHandler *busyHandler)
    : m_inMemory(0), m_file(file), m_name(name), m_settings(settings), m_handle(0), m_transaction(0),
      m_functions(functions), m_recovery(recovery), m_busyHandler(busyHandler), m_useBusyHandler(useBusyHandler),
      m_attached(0), m_hasCollation(0), m_state(0), m_makeBackup(makeBackup), m_checkPath(emptyText), m_checkHandle(-1),
      m_openError(0), m_collation(0), m_empty(0)
{
}

CHBSqlDatabase::~CHBSqlDatabase()
{
    if (m_transaction) {
        m_transaction->rollback();
        delete m_transaction;
        m_transaction = 0;
    }
    delete m_collation;
    m_collation = 0;
    close();
}
