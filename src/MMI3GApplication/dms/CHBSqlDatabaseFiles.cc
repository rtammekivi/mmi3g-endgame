/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1El=0x08323518 fopen=0x0804b778 fclose=0x0804b98c open=0x0804cc5c _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CHBSqlDatabase=0x09488cd0 _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlDatabaseC2EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x083261e0 _ZN14CHBSqlDatabaseD0Ev=0x08325110 _ZN14CHBSqlDatabaseD1Ev=0x083251b4 _ZN14CHBSqlDatabaseD2Ev=0x08325250 _ZN14CHBSqlDatabase9checkFileEPKcR9CHBString=0x08325fd4 _ZN14CHBSqlDatabase14checkIntegrityER9CHBString=0x08324df0 _ZN14CHBSqlDatabase4openEv=0x08325bfc _ZN14CHBSqlDatabase5closeEv=0x083250a0 _ZN14CHBSqlDatabase13executeDirectEPKcz=0x08324a54 _ZN14CHBSqlDatabase7prepareEPKcR15CHBSqlStatementPi=0x08325648 _ZN14CHBSqlDatabase10openHandleEv=0x08325eec _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN14CHBSqlSettingsC1ERKS_=0x0832448c _ZN15CHBSqlStatementC1EP12sqlite3_stmtP14CHBSqlDatabase=0x083239dc _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 remove=0x08049c04 _ZN14CHBSqlMetadataC1Eiii=0x0832445a */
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

extern const char sourceFile[] __asm__("s_09488d00");
extern const char readMode[] __asm__("s_09488f78");
extern const char writeError[] __asm__("s_09488f7c");
extern const char readError[] __asm__("s_09488fa0");
extern const char memoryError[] __asm__("s_09488fc8");
extern const char notOpenedText[] __asm__("s_09488ff4");
extern const char closeError[] __asm__("s_09489020");
extern const char integrityError[] __asm__("s_09489048");
extern const char integrityCheck[] __asm__("s_09488f0c");
extern const char checkOpenText[] __asm__("s_094890b8");
extern const char noAccessText[] __asm__("s_094890d8");
extern const char stillExistsText[] __asm__("s_09489108");
extern const CHBTraceInfo copyTrace __asm__("d_09cd8c1c");
extern const CHBTraceInfo backupTrace __asm__("d_09cd8c34");
extern const CHBTraceInfo openTrace __asm__("d_09cd8c40");
extern "C" void *fopen(const char *path, const char *mode);
extern "C" int fclose(void *file);
extern "C" int open(const char *path, int flags, ...);
void registerFunctions(sqlite3 *handle) __asm__("FUN_0833331c");

static inline int isUnavailable(int code)
{
    return code == SQLITE_BUSY || code == SQLITE_IOERR;
}

static inline int isMissing(int code)
{
    return code == 0 || code == 2;
}

int CHBSqlDatabase::fileState(const CHBString &file)
{
    void *handle = fopen(file.c_str(), readMode);
    int state;
    if (handle) {
        fclose(handle);
        state = 0;
    } else {
        int code = *hbErrno();
        if (isMissing(code))
            state = -1;
        else
            state = code;
    }
    return state;
}

int CHBSqlDatabase::openCheckFile()
{
    m_checkHandle = ::open(m_checkPath.c_str(), 0x11a, 0x180);
    if (m_checkHandle != -1)
        return hbFileSize(m_checkPath.c_str());
    return -1;
}

void CHBSqlDatabase::writeCheckFile(unsigned char state, int rewind)
{
    if (rewind && !truncateCheckFile())
        return;
    hbWrite(m_checkHandle, &state, 1);
}

void CHBSqlDatabase::copyFile(const CHBString &target)
{
    CHBTrace trace(&copyTrace);
    int out = hbOpen(target.c_str(), 0, 0x1b6);
    if (out != -1) {
        int in = hbOpen(m_file.c_str(), 0x301, 0x1b6);
        if (in != -1) {
            int size = hbFileSize(target.c_str());
            int ok = 1;
            if (size > 0x19000)
                size = 0x19000;
            if (size > 0) {
                char *data = new char[size];
                if (data) {
                    int count;
                    do {
                        count = hbRead(out, data, size);
                        if (count > 0) {
                            if (hbWriteAll(in, data, count) != count) {
                                ok = 0;
                                trace.info(writeError, *hbErrno());
                            }
                        } else if (count != 0) {
                            ok = 0;
                            trace.info(readError, *hbErrno());
                        } else {
                            break;
                        }
                    } while (ok);
                    delete[] data;
                } else {
                    trace.info(memoryError, size);
                }
            }
            hbClose(in);
            if (!ok)
                hbUnlink(m_file.c_str());
        }
        hbClose(out);
    }
}

static inline int isPositive(int value)
{
    if (value > 0)
        return 1;
    return 0;
}

bool CHBSqlDatabase::recover()
{
    close();
    CHBString journal = journalPath();
    CHBString backup = backupPath();
    remove(journal.c_str());
    int state = fileState(backup);
    if (isPositive(state))
        state = 0;
    if (state == 0) {
        removeDatabase();
        copyFile(backup);
        sqlite3 *handle = 0;
        int code = sqlite3_open(m_file.c_str(), &handle);
        if (code != SQLITE_OK) {
            sqlite3_close(handle);
            handle = 0;
            m_handle = handle;
            close();
            m_openError = SQL_REMOVE_FAILED;
            removeDatabase();
            remove(backup.c_str());
        } else {
            m_handle = handle;
            writeCheckFile(CHECK_FILE_RESTORE_CHECK, 0);
            sqlite3_stmt *prepared = 0;
            const char *tail = 0;
            if (sqlite3_prepare_v2(m_handle, integrityCheck, -1, &prepared, &tail) == SQLITE_OK) {
                if (prepared) {
                    if (!tail || *tail)
                        hbAssertFailed(1233, sourceFile);
                    CHBSqlStatement statement(prepared, this);
                    statement.finalize();
                }
                writeCheckFile(CHECK_FILE_RESTORED, 0);
                close();
                m_openError = SQL_RESTORED;
            } else {
                close();
                m_openError = SQL_REMOVED;
                removeDatabase();
                remove(backup.c_str());
            }
        }
    } else {
        removeDatabase();
        m_openError = SQL_REMOVED;
    }
    return false;
}

bool CHBSqlDatabase::prepare(const char *sql, CHBSqlStatement &statement, int *empty)
{
    bool ok = false;
    if (isOpen()) {
        *empty = 0;
        sqlite3_stmt *prepared = 0;
        const char *tail = 0;
        int code = sqlite3_prepare_v2(m_handle, sql, -1, &prepared, &tail);
        if (code == SQLITE_OK) {
            *empty = prepared == 0;
            if (prepared) {
                if (!tail || *tail)
                    hbAssertFailed(1139, sourceFile);
                CHBSqlStatement next(prepared, this);
                statement = next;
                ok = true;
            }
        } else if (isCorrupt(code)) {
            ok = recover();
        }
    }
    return ok;
}

bool CHBSqlDatabase::checkBackup(int *error)
{
    CHBTrace trace(&backupTrace);
    if (isOpen())
        return true;
    bool ok = false;
    sqlite3 *handle = 0;
    int code = sqlite3_open(m_file.c_str(), &handle);
    if (code != SQLITE_OK) {
        *error = code;
        trace.info(notOpenedText, code);
        if (sqlite3_close(handle) != SQLITE_OK)
            trace.info(closeError, m_file.c_str());
        handle = 0;
    } else {
        m_handle = handle;
        CHBString message;
        CHBSqlResult result = checkIntegrity(message);
        if (result.isOk()) {
            writeCheckFile(CHECK_FILE_RESTORED, 0);
            ok = true;
        } else {
            trace.info(integrityError, result.m_code, message.c_str());
        }
        if (sqlite3_close(handle) != SQLITE_OK)
            trace.info(closeError, m_file.c_str());
    }
    m_handle = 0;
    return ok;
}

bool CHBSqlDatabase::restore(const CHBString &backup)
{
    bool ok = false;
    removeDatabase();
    if (fileState(backup) == 0) {
        copyFile(backup);
        writeCheckFile(CHECK_FILE_RESTORE_CHECK, 0);
        int error = 0;
        if (checkBackup(&error)) {
            m_openError = SQL_RESTORED;
            ok = true;
        } else if (isUnavailable(error) || error == SQLITE_CANTOPEN) {
            m_openError = SQL_RESTORED;
            ok = true;
        } else {
            hbUnlink(m_file.c_str());
            hbUnlink(backup.c_str());
            m_openError = SQL_REMOVED;
        }
    } else {
        hbUnlink(backup.c_str());
        m_openError = SQL_REMOVED;
    }
    return ok;
}

bool CHBSqlDatabase::restore()
{
    bool ok = false;
    if (m_checkHandle != -1) {
        CHBString backup = backupPath();
        if (restore(backup)) {
            writeCheckFile(CHECK_FILE_RESTORED, 0);
            ok = true;
        }
    }
    return ok;
}

void CHBSqlDatabase::backup(const CHBString &file)
{
    bool ok = false;
    if (m_makeBackup) {
        writeCheckFile(CHECK_FILE_BACKUP_CHECK, 0);
        int error = 0;
        if (checkBackup(&error))
            ok = true;
        if (isUnavailable(error) || error == SQLITE_CANTOPEN) {
            writeCheckFile(CHECK_FILE_BACKUP_DONE, 0);
            return;
        }
    }
    if (!ok && restore(file))
        writeCheckFile(CHECK_FILE_BACKUP_DONE, 0);
}
