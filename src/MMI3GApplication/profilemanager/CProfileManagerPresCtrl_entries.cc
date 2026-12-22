/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBSqlRowC1Ev=0x08f5b518 _ZN9CHBSqlRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceProfileSpecificSizeViewChanged __asm__("d_09cffcac");
extern const CHBTraceInfo traceProfileSpecificTopDestSizeViewChanged __asm__("d_09cffca0");
extern const char s_0968ae3c[];
extern const char s_0968aff4[];
extern const char s_0968b024[];
extern const char s_0968b014[];
extern const char s_0968b01c[];
extern const char s_0968b050[];
extern const char s_0968b070[];
extern const char s_0968b094[];
extern const char s_0968b124[];

void CProfileManagerPresCtrl::profileSpecificSizeViewChanged()
{
    CHBTrace trace(&traceProfileSpecificSizeViewChanged);
    unsigned count = 0;
    CHBVariant value;
    CHBSqlRow row;
    if (m_entryCountView->status() == 1) {
        m_entryCountView->fetchRow(0, &row);
        value = row.value(0);
        count = value.toUInt();
    } else {
        trace.error(s_0968ae3c);
    }
    if (trace.isEnabled(64))
        trace.debug(s_0968aff4, count, maximumLocalEntries());
    bool available = count < maximumLocalEntries();
    trace.info(s_0968b024, available ? s_0968b014 : s_0968b01c);
    setNewEntryAvailable(available);
    if (m_topDestCountView == 0 && m_dms != 0)
        m_topDestCountView = m_dms->createView(this, s_0968b050, 0, -1, 0, 0, 0, -1);
}

void CProfileManagerPresCtrl::profileSpecificTopDestSizeViewChanged()
{
    CHBTrace trace(&traceProfileSpecificTopDestSizeViewChanged);
    unsigned count = 0;
    CHBVariant value;
    CHBSqlRow row;
    if (m_topDestCountView->status() == 1) {
        m_topDestCountView->fetchRow(0, &row);
        value = row.value(0);
        count = value.toUInt();
    }
    m_topDestCountView->release();
    m_topDestCountView = 0;
    if (trace.isEnabled(64))
        trace.debug(s_0968b070, count, maximumTopDestEntries());
    bool available = count < maximumTopDestEntries();
    trace.info(s_0968b094, available ? s_0968b014 : s_0968b01c);
    setNewTopDestEntryAvailable(available);
    if (m_afterTopDestSize) {
        typedef void (*Function)(void *);
        CMemberCall next = memberCall(m_afterTopDestSize);
        m_afterTopDestSize = 0;
        Function function = (next.m_function & 1)
            ? *(Function *)(*(int *)((char *)this + next.m_offset) + next.m_function - 1)
            : (Function)next.m_function;
        function((char *)this + next.m_offset);
    }
}

void CProfileManagerPresCtrl::requestEntryMeter()
{
    m_entryMeterView = m_dms->createView(this, s_0968b124, 0, -1, 0, 0, 0, -1);
}
