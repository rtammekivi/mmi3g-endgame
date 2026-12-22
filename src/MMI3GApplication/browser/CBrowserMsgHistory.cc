/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 __sdivsi3_i4=0x08048e3c */
#include "CHBEZWorkerThread.h"

extern const char s_start[] __asm__("s_094eca04");
extern const char s_entry[] __asm__("s_094eca3c");
extern const char s_end[] __asm__("s_094eca5c");
extern const char s_empty[] __asm__("d_094eca38");

CHBString messageName(int kind) __asm__("FUN_083a6b7c");
CHBString stateName(int state) __asm__("FUN_083a67d0");
CHBString keyName(int key) __asm__("FUN_083a7204");

void CBrowserMsgHistory::add(int kind, int detail)
{
    Entry entry(kind, detail);
    m_entries[m_next] = entry;
    m_next = (m_next + 1) % m_capacity;
    if (m_count < m_capacity)
        m_count++;
}

void CBrowserMsgHistory::dump()
{
    CHBTrace trace(&traceHistory);
    CHBString name;
    CHBString detail;
    int index = m_next - 1;
    trace.error(s_start);
    for (int i = 0; i < m_count; i++) {
        name = messageName(m_entries[index].m_kind);
        detail = s_empty;
        if (m_entries[index].m_kind == 2)
            detail = stateName(m_entries[index].m_detail);
        else if (m_entries[index].m_kind == 9)
            detail = keyName(m_entries[index].m_detail);
        trace.error(s_entry, i, name.c_str(), detail.c_str());
        index = (index + m_capacity - 1) % m_capacity;
    }
    trace.error(s_end);
}
