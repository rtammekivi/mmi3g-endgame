/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CBSSMessageC1EP15CSGBluetoothApi13CBSSMessageId=0x0848227c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGBluetoothApi.h"

extern const CHBTraceInfo traceConnectionHistoryEntryRemove __asm__("d_09cdca28");
extern const char msgConnectionHistoryEntryRemove[] __asm__("s_0951f954");
extern const CBSSMessageId idConnectionHistoryEntryRemove __asm__("d_0951f994");
extern const char nameConnectionHistoryEntryRemove[] __asm__("s_0951f99c");
extern const char argAddress[] __asm__("s_0951f6c4");
extern const char argService[] __asm__("s_0951f9c4");

int CSGBluetoothApi::Call_BSS_GAP_ConnectionHistoryEntryRemove(const CHBString &a, const CHBString &b, int c)
{
    CHBTrace trace(&traceConnectionHistoryEntryRemove);
    trace.info(msgConnectionHistoryEntryRemove);
    CBSSMessage msg(this, idConnectionHistoryEntryRemove);
    CBSSHandle *handle = lookup(nameConnectionHistoryEntryRemove);
    if (handle != 0) {
        int ok = 0;
        if (handle->check(argAddress, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argService, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
