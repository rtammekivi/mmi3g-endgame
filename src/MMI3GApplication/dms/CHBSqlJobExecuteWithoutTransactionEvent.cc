/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/dms */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN12CHBSqlResultC1Ei=0x08323508 _ZTV39CHBSqlJobExecuteWithoutTransactionEvent=0x09487e80 _ZN39CHBSqlJobExecuteWithoutTransactionEventC1EiiiiiiRK9CHBString=0x0831a688 */
#pragma interface

#include "CHBSqlJob.h"

class CHBSqlJobExecuteWithoutTransactionEvent : public CHBSqlJobEvent {
public:
    CHBSqlJobExecuteWithoutTransactionEvent(int client, int id, int lastId, int executed, int version, int changes,
                                            const CHBString &name);
    virtual ~CHBSqlJobExecuteWithoutTransactionEvent();

private:
    int m_executed;
    int m_lastId;
    int m_version;
    int m_changes;
    CHBString m_name;
};

CHBSqlJobExecuteWithoutTransactionEvent::CHBSqlJobExecuteWithoutTransactionEvent(int client, int id, int lastId,
                                                                                 int executed, int version,
                                                                                 int changes, const CHBString &name)
    : CHBSqlJobEvent(client, id, CHBSqlResult(SQL_OK), sqlNoMessage), m_executed(executed), m_lastId(lastId),
      m_version(version), m_changes(changes), m_name(name)
{
}
