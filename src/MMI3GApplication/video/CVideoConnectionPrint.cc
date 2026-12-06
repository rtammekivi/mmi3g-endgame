/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char msgPrintTable[] __asm__("s_095168d0");
extern const char msgPrintTableEmpty[] __asm__("s_09516918");
const char *watchdogName(const void *entry) __asm__("FUN_08429718");

struct CVMTable {
    int m_count;
    const void *entry(int i) const __asm__("FUN_08433de0");
};

class CVideoConnection {
public:
    void printVideoWatchdogTable(const CVMTable &table) __asm__("FUN_08433e18");

private:
    int m_0;
    unsigned char m_src;
    unsigned char m_sink;
};

void CVideoConnection::printVideoWatchdogTable(const CVMTable &table)
{
    CHBTrace trace(&traceVideoConnection);
    if (table.m_count != 0) {
        for (int i = 0; i < table.m_count; i++) {
            const char *name = watchdogName(table.entry(i));
            trace.info(msgPrintTable, i, m_src, m_sink, name);
        }
    } else {
        trace.info(msgPrintTableEmpty);
    }
}
