/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CHBEZWorkerThreadC1ERK22CBrowserThreadSettings=0x083a8480 _ZN17CHBEZWorkerThreadD1Ev=0x083a8384 _ZN22CBrowserThreadSettingsC1ERKS_=0x083a20c4 _ZN22CBrowserThreadSettingsD1Ev=0x083a12b4 */
#include "CHBEZWorkerThread.h"

class CHBThreadRunner {
public:
    void run(CHBWorkerThread *worker) __asm__("FUN_08083618");
};

void runBrowserThread(CBrowserThreadSettings *const *settings, CHBThreadRunner *runner) __asm__("FUN_083a2128");

void runBrowserThread(CBrowserThreadSettings *const *settings, CHBThreadRunner *runner)
{
    CHBEZWorkerThread worker((CBrowserThreadSettings(**settings)));
    runner->run(&worker);
}
