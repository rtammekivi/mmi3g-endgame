/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int dsdk_ClearList(void **list) __asm__("FUN_080903a4");
int StarRec_LL_deInit(void *list) __asm__("FUN_08046be0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int dsdk_FreeList(void ***pp) __asm__("FUN_08090444");

int dsdk_FreeList(void ***pp)
{
    int ret = 0;

    if (pp == 0 || *pp == 0)
        ret = 3;
    else if (**pp != 0) {
        ret = dsdk_ClearList(*pp);
        if (StarRec_LL_deInit(*pp) != 0)
            ret = 1;
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}
