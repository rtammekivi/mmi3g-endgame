/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CVMValueD1Ev=0x0807d524 _ZN8CVMTableC1Ev=0x084331c0 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");
extern const char msgNoPersistencyStandard[] __asm__("s_0951662c");
extern const char msgGetWatchdogTable[] __asm__("s_09516a24");
extern const char msgNoPersistencyTable[] __asm__("s_09516a50");

struct CVMValue {
    char m_0[24];
    ~CVMValue();
    int toInt(int *out) __asm__("FUN_08433184");
};

struct CVMTable {
    char m_0[24];
    CVMTable();
    int assign(const CVMValue &v) __asm__("FUN_08434320");
};

struct CVMPersistency {
    CVMValue get(unsigned char src, unsigned char sink, const int &feature) __asm__("FUN_0842e4f0");
};

class CVideoConnection {
public:
    int getVideoStandard() __asm__("FUN_084331e0");
    CVMTable getVideoWatchdogTable() __asm__("FUN_08434560");
    void printVideoWatchdogTable(const CVMTable &table) __asm__("FUN_08433e18");

private:
    CVMPersistency *m_persistency;
    unsigned char m_src;
    unsigned char m_sink;
};

int CVideoConnection::getVideoStandard()
{
    CHBTrace trace(&traceVideoConnection);
    int result = 0;
    if (m_persistency) {
        CVMValue value = m_persistency->get(m_src, m_sink, 4);
        value.toInt(&result);
    } else {
        trace.error(msgNoPersistencyStandard);
    }
    return result;
}

CVMTable CVideoConnection::getVideoWatchdogTable()
{
    CHBTrace trace(&traceVideoConnection);
    trace.info(msgGetWatchdogTable);
    CVMTable table;
    if (m_persistency) {
        {
            CVMValue value = m_persistency->get(m_src, m_sink, 8);
            table.assign(value);
        }
        printVideoWatchdogTable(table);
    } else {
        trace.error(msgNoPersistencyTable);
    }
    return table;
}
