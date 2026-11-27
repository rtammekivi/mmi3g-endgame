/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_not_implemented[] __asm__("s_0838384c");

int SAP_abortDisconnectCb(struct sap_module *m) __asm__("FUN_081d22b8");

int SAP_abortDisconnectCb(struct sap_module *m)
{
    sap_trace(3, m, msg_not_implemented);
    return 1;
}
