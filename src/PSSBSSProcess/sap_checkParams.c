/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_null_comp[] __asm__("s_08383720");
extern const char msg_null_message[] __asm__("s_08383750");

int sap_checkParams(struct sap_module *compHandle, void *message)
{
    if (compHandle == 0) {
        sap_trace(3, 0, msg_null_comp);
        return 1;
    }
    if (message == 0) {
        sap_trace(3, 0, msg_null_message);
        return 1;
    }
    return 0;
}
