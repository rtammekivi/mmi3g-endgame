/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

int sap_getTransaction(struct sap_module *m, struct gcf_header *msg, int *transaction)
{
    if (transaction != 0)
        *transaction = msg->transaction;
    return 0;
}
