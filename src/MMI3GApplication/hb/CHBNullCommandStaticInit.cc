/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBTraceCommandC1EPFivEPKcS3_=0x0807c028 _ZN15CHBTraceCommandD1Ev=0x0807c174 */
#include "CHBThreadLocalBase.h"

class CHBTraceCommand {
public:
    CHBTraceCommand(int (*handler)(), const char *name, const char *help);
    ~CHBTraceCommand();

    int m_0[7];
};

int doNothing() __asm__("FUN_0807bda0");
extern const char dummyName[] __asm__("s_093d5790");
extern CHBTraceCommand nullCommand __asm__("d_09a6b538");

void staticInitHBNullCommand(int initialize, int priority) __asm__("FUN_0807bf88");

void staticInitHBNullCommand(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&nullCommand) CHBTraceCommand(doNothing, dummyName, dummyName);
    if (int now = priority == 0xffff && initialize == 0)
        nullCommand.~CHBTraceCommand();
}
