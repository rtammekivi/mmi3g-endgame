/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"

extern const char s_file[] __asm__("s_094ece74");

extern CHBEZWorkerThread *browserWorker __asm__("d_09a37738");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void releaseMemory(CHBEZWorkerThread *worker, void *address) __asm__("FUN_083ad594");
void browserFree(void *address) __asm__("FUN_083ad5ec");

void browserFree(void *address)
{
    CHBEZWorkerThread *worker = browserWorker;
    if (!worker)
        hbAssertFailed(81, s_file);
    else
        releaseMemory(worker, address);
}
