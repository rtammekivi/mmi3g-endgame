/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBSqlStatement.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFile[] __asm__("s_094889b4");
extern const char beginImmediate[] __asm__("s_094889d8");
extern const char beginExclusive[] __asm__("s_094889e8");
extern const char beginDeferred[] __asm__("s_094889f8");
extern const char commitText[] __asm__("s_09488a08");

int CHBSqlTransaction::begin(int mode)
{
    if (m_active)
        hbAssertFailed(47, sourceFile);
    switch (mode) {
    case TRANSACTION_IMMEDIATE:
        m_active = m_database.executeDirect(beginImmediate);
        break;
    case TRANSACTION_EXCLUSIVE:
        m_active = m_database.executeDirect(beginExclusive);
        break;
    default:
        m_active = m_database.executeDirect(beginDeferred);
        break;
    }
    return m_active;
}

int CHBSqlTransaction::commit(int restart, int mode)
{
    if (!m_active)
        hbAssertFailed(69, sourceFile);
    if (m_database.executeDirect(commitText)) {
        m_active = 0;
        if (restart) {
            if (begin(mode)) {
                m_active = 1;
                return COMMIT_OK;
            }
            return COMMIT_NOT_RESTARTED;
        }
        return COMMIT_OK;
    }
    return m_database.errorCode() == SQL_BUSY ? COMMIT_BUSY : COMMIT_FAILED;
}
