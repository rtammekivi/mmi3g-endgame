/* asmtree-cflags: -gcc=2.95 -O1 -fno-function-cse */
#include "mme.h"

#define EIO 5

int iom_get_error_info(int graph, int *err);

int iom_error(void *cc, int *err) __asm__("FUN_081b9f20");

int iom_error(void *cc, int *err)
{
    if (errno == EIO && iom_get_error_info(CC_GRAPH(cc), err) == 0)
        return *err;
    return 0;
}
