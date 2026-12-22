/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

void Udp_FreeNames(void *names)
{
    if (names != 0)
        SIG_FREE(names);
}
