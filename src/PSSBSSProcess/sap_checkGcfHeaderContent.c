/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_invalid_type[] __asm__("s_08383780");
extern const char msg_null_src_addr[] __asm__("s_083837b4");
extern const char msg_null_dest_addr[] __asm__("s_08383800");

int sap_checkGcfHeaderContent(struct sap_module *m, struct gcf_header *message, int type)
{
    int ret = 0;

    if (type != message->type) {
        sap_trace(3, m, msg_invalid_type);
        ret = 1;
    } else if (message->src_addr == 0) {
        sap_trace(3, m, msg_null_src_addr);
        ret = 1;
    } else if (message->dest_addr == 0) {
        sap_trace(3, m, msg_null_dest_addr);
        ret = 1;
    }
    return ret;
}
