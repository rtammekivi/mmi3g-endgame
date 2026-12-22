/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV15CHBSqlRecordset=0x09488b14 _ZNK15CHBSqlRecordset10columnNameEi=0x08323560 _ZNK15CHBSqlRecordset9valueTypeEi=0x08323618 _ZNK15CHBSqlRecordset5toIntEi=0x083236f0 _ZNK15CHBSqlRecordset7toInt64Ei=0x08323734 _ZNK15CHBSqlRecordset8toStringEi=0x083237c0 _ZN15CHBSqlRecordset4nextEv=0x083235a0 _ZNK15CHBSqlRecordset6toBlobEiPi=0x083237e8 _ZN15CHBSqlRecordsetC1ER15CHBSqlStatementPP12sqlite3_stmti=0x08323940 sqlite3_column_int64=0x0804b388 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiE6appendERKi=0x08323008 */
#include "CHBSqlStatement.h"
#include "CHBSqlite.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFile[] __asm__("s_09488b58");

template <> CHBList<int>::CHBList(int capacity);
template <> void CHBList<int>::append(const int &value);

CHBString CHBSqlRecordset::columnName(int column) const
{
    if (m_statement)
        return CHBString(sqlite3_column_name(*m_statement, column));
    return CHBString();
}

bool CHBSqlRecordset::next()
{
    bool found = false;
    if (!isEmpty()) {
        if (m_first) {
            m_first = 0;
            found = true;
        } else if (m_statement) {
            found = sqlite3_step(*m_statement) == SQLITE_ROW;
        }
    }
    return found;
}

int CHBSqlRecordset::valueType(int column) const
{
    int type = SQL_CELL_TEXT;
    if (isEmpty() || !m_statement) {
        hbAssertFailed(161, sourceFile);
    } else {
        switch (sqlite3_column_type(*m_statement, column)) {
        case SQLITE_INTEGER:
            type = SQL_CELL_INTEGER;
            break;
        case SQLITE_FLOAT:
            type = SQL_CELL_INTEGER;
            break;
        case SQLITE_TEXT:
            type = SQL_CELL_TEXT;
            break;
        case SQLITE_BLOB:
            type = SQL_CELL_BLOB;
            break;
        case SQLITE_NULL:
            type = SQL_CELL_NULL;
            break;
        default:
            hbAssertFailed(182, sourceFile);
        }
    }
    return type;
}

int CHBSqlRecordset::toInt(int column) const
{
    if (!isEmpty() && m_statement)
        return sqlite3_column_int(*m_statement, column);
    return 0;
}

long long CHBSqlRecordset::toInt64(int column) const
{
    if (!isEmpty() && m_statement)
        return sqlite3_column_int64(*m_statement, column);
    return 0;
}

CHBString CHBSqlRecordset::toString(int column) const
{
    return CHBString(toText(column));
}

const void *CHBSqlRecordset::toBlob(int column, int *size) const
{
    if (!isEmpty() && m_statement) {
        *size = sqlite3_column_bytes(*m_statement, column);
        return sqlite3_column_blob(*m_statement, column);
    }
    *size = 0;
    return 0;
}

CHBSqlRecordset::CHBSqlRecordset(CHBSqlStatement &statement, sqlite3_stmt **handle, int empty)
    : m_types(statement.columnCount()), m_empty(empty), m_first(1), m_statement(handle)
{
    unsigned count = statement.columnCount();
    for (unsigned i = 0; i < count; i++)
        m_types.append(statement.columnType(i));
}
