/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_not_implemented[] __asm__("s_08383878");

int SAP_abortWriteCb(struct sap_module *m) __asm__("FUN_081d22dc");

int SAP_abortWriteCb(struct sap_module *m)
{
    sap_trace(3, m, msg_not_implemented);
    return 1;
}
