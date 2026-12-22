/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CHddMgrEntry {
public:
    void construct() __asm__("FUN_0853d0c4");

    int m_data[2];
};

class CHddMgrConnection;

class CHddMgrGuard {
public:
    void construct(CHddMgrConnection *connection) __asm__("FUN_0853d274");
};

CHddMgrConnection *createConnection() __asm__("FUN_0853d0dc");

extern CHddMgrEntry hddMgrEntries[2] __asm__("d_09cdfc04");
extern CHddMgrGuard hddMgrGuard __asm__("d_09cdfbfc");
extern const CHBTraceInfo traceCHddMgrConnectionOpen __asm__("d_09cdfc5c");
extern const char textCHddMgrConnectionOpen[] __asm__("s_09553de8");
extern const CHBTraceInfo traceCHddMgrConnectionCallDevctl __asm__("d_09cdfc50");
extern const char textCHddMgrConnectionCallDevctl[] __asm__("s_09553e20");
extern const CHBTraceInfo traceCHddMgrConnectionDevctl __asm__("d_09cdfc44");
extern const char textCHddMgrConnectionDevctl[] __asm__("s_09553e60");
extern const CHBTraceInfo traceCConnectionHandlerGetConnectionFD __asm__("d_09cdfc38");
extern const char textCConnectionHandlerGetConnectionFD[] __asm__("s_09553e9c");
extern const CHBTraceInfo traceCConnectionHandlerConnect __asm__("d_09cdfc2c");
extern const char textCConnectionHandlerConnect[] __asm__("s_09553ee0");
extern const CHBTraceInfo traceCConnectionHandlerFreeConnection __asm__("d_09cdfc20");
extern const char textCConnectionHandlerFreeConnection[] __asm__("s_09553f1c");
extern const CHBTraceInfo traceCConnectionHandlerFixConnection __asm__("d_09cdfc14");
extern const char textCConnectionHandlerFixConnection[] __asm__("s_09553f60");

void staticInitCHddMgrConnection(int initialize, int priority) __asm__("FUN_0853d9cc");

void staticInitCHddMgrConnection(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCHddMgrConnectionOpen, textCHddMgrConnectionOpen);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCHddMgrConnectionCallDevctl, textCHddMgrConnectionCallDevctl);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCHddMgrConnectionDevctl, textCHddMgrConnectionDevctl);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCConnectionHandlerGetConnectionFD, textCConnectionHandlerGetConnectionFD);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCConnectionHandlerConnect, textCConnectionHandlerConnect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCConnectionHandlerFreeConnection, textCConnectionHandlerFreeConnection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCConnectionHandlerFixConnection, textCConnectionHandlerFixConnection);
    if (int now = priority == 0xffff && initialize == 1) {
        CHddMgrEntry *entry = hddMgrEntries;
        for (int i = 1; i != -1; --i) {
            entry->construct();
            ++entry;
        }
    }
    if (int now = priority == 0xffff && initialize == 1)
        hddMgrGuard.construct(createConnection());
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCConnectionHandlerFixConnection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCConnectionHandlerFreeConnection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCConnectionHandlerConnect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCConnectionHandlerGetConnectionFD);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCHddMgrConnectionDevctl);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCHddMgrConnectionCallDevctl);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCHddMgrConnectionOpen);
}
