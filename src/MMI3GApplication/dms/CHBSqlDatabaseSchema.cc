/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN15CHBSqlRecordset4nextEv=0x083235a0 _ZNK15CHBSqlRecordset8toStringEi=0x083237c0 _ZN17CHBSqlSchemaEntryC1Ev=0x08319350 _ZN17CHBSqlSchemaEntryD1Ev=0x083193a8 _ZplRK9CHBStringS1_=0x0806a180 _ZTV20CHBSqlMemoryDatabase=0x09488c64 _ZN20CHBSqlMemoryDatabaseC1ERK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsii=0x08324168 _ZN12CHBSqlResultC1El=0x08323518 fopen=0x0804b778 fclose=0x0804b98c open=0x0804cc5c _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV14CHBSqlDatabase=0x09488cd0 _ZN14CHBSqlDatabaseC1EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x08325f34 _ZN14CHBSqlDatabaseC2EPKcRK9CHBStringRK14CHBSqlSettingsP15CHBSqlFunctionsP14CHBSqlRecoveryiiP17CHBSqlBusyHandler=0x083261e0 _ZN14CHBSqlDatabaseD0Ev=0x08325110 _ZN14CHBSqlDatabaseD1Ev=0x083251b4 _ZN14CHBSqlDatabaseD2Ev=0x08325250 _ZN14CHBSqlDatabase9checkFileEPKcR9CHBString=0x08325fd4 _ZN14CHBSqlDatabase14checkIntegrityER9CHBString=0x08324df0 _ZN14CHBSqlDatabase4openEv=0x08325bfc _ZN14CHBSqlDatabase5closeEv=0x083250a0 _ZN14CHBSqlDatabase13executeDirectEPKcz=0x08324a54 _ZN14CHBSqlDatabase7prepareEPKcR15CHBSqlStatementPi=0x08325648 _ZN14CHBSqlDatabase10openHandleEv=0x08325eec _ZN14CHBSqlSettingsC1Ev=0x0832446e _ZN14CHBSqlSettingsC1ERKS_=0x0832448c _ZN15CHBSqlStatementC1EP12sqlite3_stmtP14CHBSqlDatabase=0x083239dc _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 memcpy=0x08049910 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 remove=0x08049c04 _ZN14CHBSqlMetadataC1Eiii=0x0832445a */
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

extern const char memoryName[] __asm__("s_09488c94");
extern const char memoryFile[] __asm__("s_09488ca4");
extern const char schemaVersion[] __asm__("s_09489148");
extern const char pragmaText[] __asm__("s_09489160");
extern const char versionSuffix[] __asm__("s_09489168");
extern const char dotText[] __asm__("s_094891b0");
extern const char tableText[] __asm__("s_094891b4");
extern const char indexText[] __asm__("s_094891bc");
extern const char viewText[] __asm__("s_094891c4");
extern const char triggerText[] __asm__("s_094891cc");
extern const char selectSchema[] __asm__("s_094891d4");
extern const char selectFrom[] __asm__("s_09489218");
extern const char masterSuffix[] __asm__("s_09489240");

CHBSqlMemoryDatabase::CHBSqlMemoryDatabase(const CHBString &file, const CHBSqlSettings &settings,
                                           CHBSqlFunctions *functions, int useBusyHandler, int makeBackup)
    : CHBSqlDatabase(memoryFile, CHBString(memoryName), settings, functions, 0, useBusyHandler, makeBackup, 0)
{
    m_inMemory = 1;
}

bool CHBSqlDatabase::readVersion(int *version)
{
    bool ok = true;
    CHBSqlStatement statement(this);
    if (prepare(schemaVersion, statement, &m_empty)) {
        if (statement.query(*version)) {
            int part = *version;
            for (int i = 0; i < m_attached.count() && ok; i++) {
                CHBString sql(pragmaText);
                sql.append(m_attached[i]);
                sql.append(versionSuffix);
                if (prepare(sql.c_str(), statement, &m_empty)) {
                    if (statement.query(part)) {
                        *version += part;
                    } else {
                        ok = false;
                        *version = 0;
                    }
                } else {
                    ok = false;
                    *version = 0;
                }
            }
        }
        if (!statement.finalize())
            ok = false;
    }
    return ok;
}

void CHBSqlDatabase::readTables(CHBSqlStatement &statement, CHBSqlSchema &schema, const CHBString &name)
{
    CHBSqlRecordset recordset;
    if (statement.query(recordset)) {
        while (recordset.next()) {
            CHBString type = recordset.toString(0);
            CHBSqlSchemaEntry entry;
            if (name.isEmpty()) {
                entry.m_name = recordset.toString(1);
                entry.m_table = recordset.toString(2);
                entry.m_sql = recordset.toString(3);
            } else {
                entry.m_name = name + CHBString(dotText) + recordset.toString(1);
                entry.m_table = name + CHBString(dotText) + recordset.toString(2);
                entry.m_sql = recordset.toString(3);
            }
            if (type == CHBString(tableText))
                schema.m_tables[0].append(entry);
            else if (type == CHBString(indexText))
                schema.m_tables[1].append(entry);
            else if (type == CHBString(viewText))
                schema.m_tables[2].append(entry);
            else if (type == CHBString(triggerText))
                schema.m_tables[3].append(entry);
        }
    }
    statement.finalize();
}

bool CHBSqlDatabase::readSchema(CHBSqlStatement &statement, CHBSqlSchema &schema, const CHBString &name)
{
    int version;
    if (statement.query(version))
        schema.m_version = version;
    bool ok = statement.finalize();
    if (ok) {
        CHBSqlStatement tables(this);
        if (name.isEmpty()) {
            if (prepare(selectSchema, tables, &m_empty))
                readTables(tables, schema, name);
        } else {
            CHBString sql(selectFrom);
            sql.append(name);
            sql.append(masterSuffix);
            if (prepare(sql.c_str(), tables, &m_empty))
                readTables(tables, schema, name);
        }
        if (!tables.finalize())
            ok = false;
    }
    return ok;
}

bool CHBSqlDatabase::getSchema(CHBSqlSchema &schema)
{
    bool ok = false;
    schema.clear();
    if (isOpen()) {
        CHBSqlStatement statement(this);
        if (prepare(schemaVersion, statement, &m_empty)) {
            CHBString name;
            if (readSchema(statement, schema, name)) {
                ok = true;
                for (int i = 0; i < m_attached.count() && ok; i++) {
                    CHBString sql(pragmaText);
                    sql.append(m_attached[i]);
                    sql.append(versionSuffix);
                    if (prepare(sql.c_str(), statement, &m_empty))
                        ok = readSchema(statement, schema, m_attached[i]);
                    else
                        ok = false;
                }
            }
        }
        if (!statement.finalize())
            ok = false;
    }
    return ok;
}
