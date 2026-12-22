/* cflags: -gcc=3.3 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface

#include "CProfileManagerCommand.h"

extern const CHBTraceInfo tracePerformCommand __asm__("d_09cfff88");
extern const char s_0968e8b8[];
extern const char s_0968e8c4[];
extern const char s_0968e8dc[];

class CProfileManagerMoveHomeProfile : public CProfileManagerTransactionCommand {
public:
    virtual void performCommand() __asm__("FUN_0889bd90");

private:
    CHBDmsSqlView *m_view;
    int m_profileId;
};

void CProfileManagerMoveHomeProfile::performCommand()
{
    CHBTrace trace(&tracePerformCommand);
    if (m_transaction == 0) {
        m_transaction = m_dms->createTransaction(this, 0);
        if (m_transaction != 0) {
            CHBVariant argument;
            argument.set(m_profileId);
            m_view = m_dms->createView(this, s_0968e8b8, 0, -1, 0, 0, &argument, -1);
        } else {
            trace.info(s_0968e8c4);
            m_handler->ansUpdateProfile(0);
        }
    } else {
        trace.info(s_0968e8dc);
        m_handler->ansUpdateProfile(0);
    }
}
