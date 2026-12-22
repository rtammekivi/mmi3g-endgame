/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConfig __asm__("d_09cdb948");
extern const char msgGetInOutMappingTableRow[] __asm__("s_09510610");

struct SInOutMapping {
    unsigned char m_source;
    unsigned char m_sink;
    char m_2[10];
};

extern const unsigned char inOutMappingRowCount __asm__("d_095d00a8");
extern SInOutMapping inOutMappingTable[] __asm__("d_09cf5a5c");

class CVideoManagementDevCtrlConfig {
public:
    static int getInOutMappingTableRow(int source, int sink, unsigned char &row) __asm__("FUN_08427090");
};

int CVideoManagementDevCtrlConfig::getInOutMappingTableRow(int source, int sink, unsigned char &row)
{
    bool found = false;
    CHBTrace trace(&traceVideoConfig);
    trace.info(msgGetInOutMappingTableRow, source, sink);
    for (unsigned char i = row; i < inOutMappingRowCount && !found; i++) {
        if (source == inOutMappingTable[i].m_source && sink == inOutMappingTable[i].m_sink) {
            row = i;
            found = true;
        }
    }
    return found;
}
