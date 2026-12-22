/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern int Udp_trace __asm__("d_08180bd0");

struct UdpOwner {
    int f0[65];
    int *counts;
};

extern char s_0817a6b0[];

int Udp_TraceActivated(struct UdpOwner *owner, int count)
{
    if (Udp_trace != 0)
        Lex_Trace(s_0817a6b0, count,
            *owner->counts);
    return 0;
}
