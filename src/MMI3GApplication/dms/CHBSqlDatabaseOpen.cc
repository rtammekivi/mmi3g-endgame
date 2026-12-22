/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN15CHBSqlRecordset4nextEv=0x083235a0 _ZNK15CHBSqlRecordset8toStringEi=0x083237c0 _ZN12CHBSqlResultC1El=0x08323518 fopen=0x0804b778 fclose=0x0804b98c open=0x0804cc5c _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CHBSqlDatabase=0x09488cd0 _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlDatabaseC2EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x083261e0 _ZN14CHBSqlDatabaseD0Ev=0x08325110 _ZN14CHBSqlDatabaseD1Ev=0x083251b4 _ZN14CHBSqlDatabaseD2Ev=0x08325250 _ZN14CHBSqlDatabase9checkFileEPKcR9CHBString=0x08325fd4 _ZN14CHBSqlDatabase14checkIntegrityER9CHBString=0x08324df0 _ZN14CHBSqlDatabase4openEv=0x08325bfc _ZN14CHBSqlDatabase5closeEv=0x083250a0 _ZN14CHBSqlDatabase13executeDirectEPKcz=0x08324a54 _ZN14CHBSqlDatabase7prepareEPKcR15CHBSqlStatementPi=0x08325648 _ZN14CHBSqlDatabase10openHandleEv=0x08325eec _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN14CHBSqlSettingsC1ERKS_=0x0832448c _ZN15CHBSqlStatementC1EP12sqlite3_stmtP14CHBSqlDatabase=0x083239dc _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 remove=0x08049c04 _ZN14CHBSqlMetadataC1Eiii=0x0832445a */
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

extern const char checkOpenText[] __asm__("s_094890b8");
extern const char noAccessText[] __asm__("s_094890d8");
extern const char stillExistsText[] __asm__("s_09489108");
extern const char emptyText[] __asm__("d_09489144");
extern const char integrityCheck[] __asm__("s_09488f0c");
extern const char okText[] __asm__("s_09488f24");
extern const char prepareErrorText[] __asm__("s_09488f28");
extern const char statementErrorText[] __asm__("s_09488f50");
extern const CHBTraceInfo openTrace __asm__("d_09cd8c40");
void registerFunctions(sqlite3 *handle) __asm__("FUN_0833331c");

enum { ELONGNAME = 302 };

void CHBSqlDatabase::checkFiles()
{
    CHBString journal = journalPath();
    CHBString backup = backupPath();
    if (m_checkHandle != -1)
        hbClose(m_checkHandle);
    fileState(m_checkPath);
    int state = fileState(journal);
    if (state > 0) {
        if (state == ELONGNAME)
            hbUnlink(journal.c_str());
    }
    state = fileState(backup);
    if (state > 0) {
        if (state == ELONGNAME)
            hbUnlink(backup.c_str());
    }
    state = fileState(m_file);
    if (state > 0) {
        if (state == ELONGNAME) {
            removeDatabase();
            copyFile(backup);
        }
    }
    int size = openCheckFile();
    if (((m_checkHandle != -1) & (size > 0)) != 0) {
        switch (checkFileState()) {
        case CHECK_FILE_NONE:
        case CHECK_FILE_OPEN:
            writeCheckFile(CHECK_FILE_BACKUP_DONE, 0);
            break;
        case CHECK_FILE_BACKUP_DONE:
            writeCheckFile(CHECK_FILE_BACKUP_STARTED, 0);
            if (fileState(journal) != -1)
                hbUnlink(journal.c_str());
            this->backup(backup);
            break;
        case CHECK_FILE_BACKUP_STARTED:
            if (fileState(journal) != -1) {
                writeCheckFile(CHECK_FILE_REMOVED, 0);
            } else {
                writeCheckFile(CHECK_FILE_BACKUP_CHECK, 0);
                this->backup(backup);
            }
            break;
        case CHECK_FILE_BACKUP_CHECK:
            if (!restore(backup))
                writeCheckFile(CHECK_FILE_REMOVED, 0);
            else
                writeCheckFile(CHECK_FILE_RESTORED, 0);
            break;
        case CHECK_FILE_RESTORED:
            writeCheckFile(CHECK_FILE_REMOVED, 0);
            break;
        case CHECK_FILE_RESTORE_CHECK:
            removeDatabase();
            hbUnlink(backup.c_str());
            m_openError = SQL_REMOVED;
            writeCheckFile(CHECK_FILE_REMOVED, 0);
            break;
        case CHECK_FILE_REMOVED:
            removeDatabase();
            hbUnlink(backup.c_str());
            m_openError = SQL_REMOVE_FAILED;
            break;
        default:
            writeCheckFile(CHECK_FILE_NONE, 0);
            break;
        }
    } else if (((m_checkHandle != -1) & (size == 0)) != 0) {
        writeCheckFile(CHECK_FILE_NONE, 0);
    }
}

CHBSqlResult CHBSqlDatabase::open()
{
    CHBTrace trace(&openTrace);
    if (isOpen())
        return CHBSqlResult(SQL_ALREADY_OPEN);
    if (!m_inMemory) {
        if (m_checkHandle != -1) {
            trace.info(checkOpenText);
            return CHBSqlResult(2);
        }
        m_checkPath = checkFilePath();
        checkFiles();
        if (m_checkHandle == -1) {
            trace.info(noAccessText);
            return CHBSqlResult(2);
        }
    }
    if (m_openError == SQL_REMOVE_FAILED && fileState(CHBString(m_file.c_str())) != -1) {
        trace.info(stillExistsText);
        return CHBSqlResult(m_openError);
    }
    if (m_openError != SQL_RESTORED && m_openError != SQL_REMOVED)
        m_openError = 0;
    int code = openHandle();
    if (!m_inMemory && isCorrupt(code)) {
        if (restore()) {
            code = openHandle();
            if (isCorrupt(code)) {
                CHBString backup = backupPath();
                removeDatabase();
                hbUnlink(backup.c_str());
                m_openError = SQL_REMOVED;
                openHandle();
            }
        } else {
            m_openError = SQL_REMOVED;
            openHandle();
        }
    }
    if (m_handle) {
        if (configure()) {
            registerFunctions(m_handle);
            if (m_functions)
                m_functions->registerAt(m_handle);
            if (m_useBusyHandler)
                sqlite3_busy_handler(m_handle, handleBusy, this);
        } else {
            code = errorCode();
            if (!m_inMemory && isCorrupt(code)) {
                recover();
            } else {
                sqlite3_close(m_handle);
                m_handle = 0;
            }
        }
    }
    long result = errorCode();
    if (!m_inMemory) {
        if (isCorrupt(result))
            result = recover();
        if (m_openError == SQL_RESTORED || m_openError == SQL_REMOVED) {
            close();
            return CHBSqlResult(m_openError);
        }
        if (m_openError) {
            if (!m_handle)
                m_openError = SQL_REMOVE_FAILED;
            else
                writeCheckFile(CHECK_FILE_OPEN, 0);
            return CHBSqlResult(m_openError);
        }
        writeCheckFile(CHECK_FILE_OPEN, 0);
    }
    return CHBSqlResult(result);
}

CHBSqlResult CHBSqlDatabase::checkIntegrity(CHBString &message)
{
    CHBSqlResult result(SQL_OK);
    int ok = 0;
    bool isChecked = false;
    bool finalized = false;
    CHBSqlStatement statement(this);
    if (prepare(integrityCheck, statement, &m_empty)) {
        for (int pass = 0; pass < 1; pass++) {
            CHBSqlRecordset recordset;
            if (statement.query(recordset) && recordset.next()) {
                message = recordset.toString(0);
                ok = message == CHBString(okText);
            }
            finalized = statement.finalize();
        }
        isChecked = true;
    } else {
        result = CHBSqlResult(errorCode());
        message.format(prepareErrorText, errorMessage());
    }
    if (isChecked) {
        if (!ok) {
            result.set(SQL_REMOVE_FAILED);
        } else if (!finalized) {
            result = CHBSqlResult(errorCode());
            message.format(statementErrorText, errorMessage());
        }
    }
    return result;
}

CHBSqlResult CHBSqlDatabase::checkFile(const char *file, CHBString &message)
{
    CHBSqlDatabase database(file, CHBString(emptyText), CHBSqlSettings(), 0, 0, 0, 1, 0);
    CHBSqlResult result = database.open();
    if (result.isOk()) {
        int ok = 0;
        bool isChecked = false;
        bool finalized = false;
        CHBSqlStatement statement(this);
        if (database.prepare(integrityCheck, statement, &m_empty)) {
            CHBSqlRecordset recordset;
            if (statement.query(recordset) && recordset.next()) {
                message = recordset.toString(0);
                ok = message == CHBString(okText);
            }
            finalized = statement.finalize();
            isChecked = true;
        } else {
            result = CHBSqlResult(database.errorCode());
            message.format(prepareErrorText, database.errorMessage());
        }
        if (isChecked) {
            if (!ok) {
                result.set(SQL_REMOVE_FAILED);
            } else if (!finalized) {
                result = CHBSqlResult(database.errorCode());
                message.format(statementErrorText, database.errorMessage());
            }
        }
        database.close();
    }
    return result;
}
