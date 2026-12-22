/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x08072630 */
#include "CHBThreadLocalBase.h"

class CHBProcess {
public:
    CHBProcess();

    int m_process;
    int m_thread;
};

extern CHBProcess invalidProcess __asm__("d_09a6b37c");

void staticInitHBInvalidProcess(int initialize, int priority) __asm__("FUN_080726f4");

void staticInitHBInvalidProcess(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&invalidProcess) CHBProcess;
}
