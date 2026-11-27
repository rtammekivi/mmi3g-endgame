/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_findPendingCall(struct oppclient_module *self, struct gcf_header *msg, int slot, struct oppclient **out)
{
    int ret = 1;
    int transaction = 0;
    int pending = 0;
    int i;
    struct gcf_header *call;

    if (self != 0) {
        oppclient_getTransaction(self, msg, &transaction);
        for (i = 0; i < self->count; i++) {
            call = self->instances[i].pending[slot];
            if (self->instances[i].state == 1 && call != 0) {
                oppclient_getTransaction(self, call, &pending);
                if (transaction == pending) {
                    ret = 0;
                    *out = &self->instances[i];
                    break;
                }
            }
        }
    }
    return ret;
}
