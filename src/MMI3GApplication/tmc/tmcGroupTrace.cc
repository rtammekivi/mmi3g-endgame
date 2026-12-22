/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memcpy */
/* asmtree-syms: memcpy=0x08049910 _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN15CTmcGroupRecordC1EPK15STmcTracedGroup=0x08f33b30 _ZN15CTmcGroupRecordD1Ev=0x0826eea4 */
#include "CTmcTraceStream.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);
int tmcTraceGroup(unsigned short code, int table, int service, int kind, const char *data) __asm__("FUN_0826eec4");

int tmcTraceGroup(unsigned short code, int table, int service, int kind, const char *data)
{
    if (navTraceEnabled(tmcTraceContext)) {
        char buffer[256];
        CTmcTraceStream stream(tmcTraceContext, buffer, sizeof buffer);
        STmcTracedGroup group;
        group.m_code = code;
        group.m_table = table;
        group.m_service = service;
        group.m_kind = kind;
        if (data) {
            memcpy(group.m_data, data, 5);
            CTmcGroupRecord record(&group);
            stream.write(&record);
        }
    }
    return 0;
}
