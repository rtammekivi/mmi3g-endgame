/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDumpList __asm__("d_09cf8aa0");
extern const char msgDumpListCount[] __asm__("s_095f4efc");
extern const char msgDumpListHead[] __asm__("s_095f4f24");
extern const char msgDumpListItem[] __asm__("s_095f4f48");

struct CPIPodDumpItem {
    long long m_id;
    int m_8;
};

struct CPIPodDumpItems {
    int m_count;
    int m_capacity;
    CPIPodDumpItem *m_data;
    CPIPodDumpItem m_default;
    CPIPodDumpItem &operator[](int i) __asm__("FUN_08788850");
};

struct CPIPodDumpList {
    void dump() __asm__("FUN_0878be5c");

    int m_0;
    int m_count;
};

void CPIPodDumpList::dump()
{
    CHBTrace trace(&traceDumpList);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(msgDumpListCount, m_count);
        CPIPodDumpItems &items = *(CPIPodDumpItems *)&m_count;
        trace.info(msgDumpListHead);
        for (int i = 0; i < m_count; i++) {
            const CPIPodDumpItem &a = items[i];
            int m8 = items[i].m_8;
            trace.info(msgDumpListItem, i, a.m_id, m8);
        }
    }
}
