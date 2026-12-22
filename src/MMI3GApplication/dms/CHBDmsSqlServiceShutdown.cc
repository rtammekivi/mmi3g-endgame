/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN16CHBDmsStringListC1Ei=0x0806c468 _ZN16CHBDmsStringListC1Ev=0x080642b0 _ZN16CHBDmsStringListC1ERKS_=0x0806c508 _ZN16CHBDmsStringListD1Ev=0x0804d4b0 _ZN9CDmsWhereC1Ev=0x08328cc4 _ZN9CDmsWhereC1ERKS_=0x08328cd8 _ZN9CDmsWhereD1Ev=0x08305d40 _ZN9CDmsOrderC1Ev=0x0810f770 _ZN9CDmsOrderD1Ev=0x08111b6c _ZN10CDmsUpdateC1ERK9CHBStringRK9CDmsWhereiiS2_=0x08332d28 _ZN10CDmsUpdateD1Ev=0x08332d6c _ZN18CDmsMultiStatementC1Ev=0x08309adc _ZN18CDmsMultiStatementC1ERKS_=0x0830a830 _ZN18CDmsMultiStatementD1Ev=0x083079ac _ZN10CDmsSelectC1ERK9CHBStringRK16CHBDmsStringListiRK9CDmsWhereRK9CDmsOrderi=0x08318510 _ZN10CDmsSelectD1Ev=0x08318428 _ZN13CDmsStatementC1Ev=0x08309a08 _ZN13CDmsStatementC1ERKS_=0x08309d88 _ZN13CDmsStatementD1Ev=0x083078fc _ZN15CHBDmsTableListC1Ev=0x08307240 _ZN15CHBDmsTableListD1Ev=0x08307954 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseiRKiRK9CHBString=0x0831de20 _ZN24CHBSqlJobExecuteExplicitC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementiRKiRK9CHBString=0x0831dea4 _ZN32CHBSqlJobExecuteMultiTransactionC1EiiP14CHBSqlDatabaseRK18CDmsMultiStatementRKiRK9CHBString=0x0831c530 _ZN19CHBSqlJobQueryMultiC1EiiP14CHBSqlDatabaseRK13CDmsStatementRKiRK9CHBString=0x0831b524 _ZN20CHBSqlJobCreateTableC1EiiP14CHBSqlDatabaseRK9CHBString13CDmsStatement=0x0831fb24 _ZN21CHBSqlJobNotifyTablesC1EiRK16CHBDmsStringListii=0x0831f674 _ZN22CHBSqlJobCloseDatabaseC1EiiP14CHBSqlDatabasei=0x083202d0 _ZN21CHBSqlJobOpenDatabaseC1EiiP14CHBSqlDatabasePK16CHBDmsCollations=0x083208b4 */
#include "CHBDmsSqlServiceImpl.h"

extern const char noText[] __asm__("d_09487014");
extern const char alreadyClosing[] __asm__("s_09486ce0");

void CHBDmsSqlServiceImpl::closeForDiagnosis()
{
    if (m_configuration && m_configuration->databases()->count() > 0)
        closeDatabases(DMS_EVENT_DIAGNOSIS);
}

void CHBDmsSqlServiceImpl::shutdown()
{
    m_shutdownResult.set(SQL_OK);
    m_shutdownText = noText;
    CHBSqlResult result = state();
    if (result.m_code) {
        ((CHBDmsAdministrationStub *)this)->sendShutdownResult(CHBSqlResult(result), CHBString(alreadyClosing));
    } else {
        m_shutdownRequest = CHBDmsAdministrationStub::newRequest();
        closeDatabases(DMS_EVENT_SHUTDOWN);
    }
}
