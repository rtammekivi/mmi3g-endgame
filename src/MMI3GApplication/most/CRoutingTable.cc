/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo routingInfo __asm__("d_09cf6a60");
extern const char routingInserted[] __asm__("d_095dcf84");

class CRouteMap {
public:
    int insert(const int &key, const int &value) __asm__("FUN_08740484");

private:
    int m_0[8];
};

class CRoutingTable {
public:
    void insertRoute(int source, int function, int instance, int target) __asm__("FUN_087404c0");

private:
    char m_0[128];
    CRouteMap m_128;
};

void CRoutingTable::insertRoute(int source, int function, int instance, int target)
{
    CHBTrace trace(&routingInfo);
    int key = (source << 8 | function) << 16 | instance;
    m_128.insert(key, target);
    trace.info(routingInserted, key, target);
}
