/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_getTransaction(struct oppclient_module *m, struct gcf_header *msg, int *transaction)
{
    if (transaction != 0)
        *transaction = msg->transaction;
    return 0;
}
