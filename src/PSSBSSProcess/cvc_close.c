/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "cvc.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int obex_sinkUnregister(void *sink) __asm__("FUN_081efef0");
int bt_coreUnregister(struct dl *r) __asm__("FUN_081ea674");

int cvc_close(struct cvc_dev **pdev) __asm__("FUN_08200da8");

int cvc_close(struct cvc_dev **pdev)
{
    int ret = 0;

    if (pdev == 0 || *pdev == 0)
        return 4;
    if (*pdev != (*pdev)->self)
        return 4;
    obex_sinkUnregister(*pdev);
    bt_coreUnregister(&(*pdev)->core.dl);
    internStarRec_PAL_free(*pdev);
    *pdev = 0;
    cvc_current = 0;
    return ret;
}
