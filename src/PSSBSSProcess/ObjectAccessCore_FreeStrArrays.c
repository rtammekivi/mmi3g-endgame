/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OAStrArrays {
    void **items;
};

int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int ObjectAccessCore_FreeStrArrays(struct OAStrArrays *a, int n) __asm__("FUN_080791fc");

int ObjectAccessCore_FreeStrArrays(struct OAStrArrays *a, int n)
{
    int ret = 1;
    int i;

    if (a == 0)
        ret = 4;
    else if (a->items != 0) {
        for (i = 0;; i++) {
            if (i >= n)
                break;
            if (a->items[i] != 0)
                GCFStrArray_DeInit(&a->items[i]);
        }
        StarRec_PAL_free(a->items);
        a->items = 0;
    }
    return ret;
}
