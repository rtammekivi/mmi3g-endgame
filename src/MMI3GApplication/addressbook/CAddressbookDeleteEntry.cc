/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CAddressbookCommand.h"
#include "CHBList.h"

extern const CHBTraceInfo traceTransactionResult __asm__("d_09cff88c");
extern const char s_09685238[];
extern const char s_09685250[];

class CAddressbookDeleteEntry : public CAddressbookTransactionCommand {
public:
    virtual void transactionResult(const CHBDmsResult &result, const CHBVariant &insertId) __asm__("FUN_0888a56c");
    virtual void performCommand() __asm__("FUN_0888a71c");

private:
    CHBList<long long> m_ids;
};

void CAddressbookDeleteEntry::transactionResult(const CHBDmsResult &result, const CHBVariant &)
{
    CHBTrace trace(&traceTransactionResult);
    bool ok = result.isOk();
    if (ok) {
        trace.info(s_09685238);
        commit();
        respond(0);
    } else {
        trace.info(s_09685250);
        cancel();
        respond(1);
    }
}
