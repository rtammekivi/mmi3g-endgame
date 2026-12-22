/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CVideoWatchdogC1ERKS_=0x08430c98 _ZN14CVideoWatchdogD1Ev=0x0842f108 _ZN19CVideoWatchdogTableD1Ev=0x08431658 */
#include "CVideoChannel.h"

extern const CHBTraceInfo traceVideoControl __asm__("d_09cdbf90");
extern const char msgSetWatchdog[] __asm__("s_09515964");
extern const char msgNoWatchdogs[] __asm__("s_095159a0");

const char *watchdogName(const CVideoWatchdog &watchdog) __asm__("FUN_08429718");

int CVideoControlInterface::enableWatchdog(CVideoConnection *connection)
{
    CHBTrace trace(&traceVideoControl);
    int ok = 1;
    CVideoWatchdogTable table = connection->getVideoWatchdogTable();
    if (table.count()) {
        for (int i = 0; i < table.count(); i++) {
            unsigned char source = connection->source();
            unsigned char sink = connection->sink();
            const char *name = watchdogName(table[i]);
            trace.info(msgSetWatchdog, i, source, sink, name);
            if (table[i].enabled())
                ok = ok && startWatchdog(connection, table[i]);
            else
                ok = ok && stopWatchdog(connection, table[i].id());
        }
    } else {
        trace.info(msgNoWatchdogs);
    }
    return ok;
}
