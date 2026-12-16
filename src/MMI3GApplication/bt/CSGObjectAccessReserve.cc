/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBSemaphoreC1Eii=0x08084800 _ZN12CHBSemaphoreD1Ev=0x08084844 atexit=0x0804bfac _ZGVZ20reserveOaReaderThrd0vE3sem=0x09cdd18c _ZZ20reserveOaReaderThrd0vE3sem=0x09cdd194 __tcf_0=0x08492b30 */
#include "CHBTrace.h"

class CHBSemaphore {
public:
    CHBSemaphore(int init, int max);
    ~CHBSemaphore();
    int lock(int timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");

private:
    char m_0[32];
};

extern const CHBTraceInfo traceOaReserve __asm__("d_09cdd180");
extern const char msgOaNoReader[] __asm__("s_095245fc");
extern int gOaReaderThreads[4] __asm__("d_09a3792c");

unsigned int reserveOaReaderThrd0() __asm__("FUN_08492b4c");
unsigned int reserveOaReaderThrd0()
{
    CHBTrace trace(&traceOaReserve);
    static CHBSemaphore sem(1, 0);
    sem.lock(-1);
    unsigned int i = 1;
    do {
        if (!gOaReaderThreads[i - 1]) {
            gOaReaderThreads[i - 1] = 1;
            break;
        }
        i++;
    } while (i <= 4);
    if (i > 4) {
        trace.error(msgOaNoReader);
        i = 0;
    }
    sem.unlock();
    return i;
}
