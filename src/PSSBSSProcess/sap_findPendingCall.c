/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

extern const char msg_found_pending[] __asm__("s_083838d0");

int sap_findPendingCall(struct sap_module *self, struct gcf_header *msg, int slot, struct sap **out)
{
    int ret = 1;
    int transaction = 0;
    int pending = 0;
    unsigned i;
    struct gcf_header *call;

    sap_getTransaction(self, msg, &transaction);
    for (i = 0; i < self->count; i++) {
        call = self->instances[i].pending[slot];
        if (self->instances[i].state == 1 && call != 0) {
            sap_getTransaction(self, call, &pending);
            if (transaction == pending) {
                sap_trace(0, 0, msg_found_pending);
                ret = 0;
                *out = &self->instances[i];
                break;
            }
        }
    }
    return ret;
}
