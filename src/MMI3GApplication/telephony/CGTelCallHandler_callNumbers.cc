/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgNumberChanged[] __asm__("s_0950adec");
extern const char msgCallNumber[] __asm__("s_0950ae00");
extern const char msgUpdateCallLists[] __asm__("s_0950ae2c");

void CGTelCallHandler::handleCallNumbers()
{
    unsigned char i = 0;
    CHBTrace trace(&traceTelCallHandler);
    unsigned char count = m_phone->callNumbers()->count();
    for (; i < m_numbers.count() && i < count; i++) {
        const CHBString &number = m_numbers[i];
        CCallNumbersProperty *property = m_phone->callNumbers();
        if (number != property->getString(&property->m_numbers, i)) {
            trace.info(msgNumberChanged);
            m_resolveStates[i] = CALL_UNRESOLVED;
        }
    }
    m_names.removeAll();
    m_numbers.removeAll();
    for (i = 0; i < count; i++) {
        if (!m_phone->callNumbers()->name(i).isEmpty() || !m_phone->callNumbers()->number(i).isEmpty())
            trace.info(msgCallNumber, i, m_phone->callNumbers()->number(i).c_str(), m_phone->callNumbers()->name(i).c_str());
        m_names.append(m_phone->callNumbers()->name(i));
        m_numbers.append(m_phone->callNumbers()->number(i));
    }
    resizeCallInfos();
    if (!resolveCallInfos()) {
        trace.info(msgUpdateCallLists);
        updateCallInfos();
    }
}
