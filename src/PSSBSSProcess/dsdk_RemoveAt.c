/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_entry {
    int (*free)(void *data);
    void *data;
};

int StarRec_LL_size(void *list, unsigned int *n) __asm__("FUN_080489bc");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int dsdk_RemoveAt(void **list, unsigned int idx) __asm__("FUN_080902cc");

int dsdk_RemoveAt(void **list, unsigned int idx)
{
    int ret = 0;
    unsigned int i = 0;
    struct dsdk_entry *e = 0;
    unsigned int n = 0;

    if (list == 0)
        ret = 3;
    else if (StarRec_LL_size(*list, &n) != 0)
        ret = 1;
    else if (idx >= n)
        ret = 4;
    else if (StarRec_LL_getFirst(*list, &e) != 0)
        ret = 1;
    else {
        while (e != 0) {
            if (idx == i) {
                if (e->free != 0 && e->free(e->data) == 0) {
                    e = 0;
                    ret = 1;
                }
                if (ret == 0) {
                    if (StarRec_LL_remove(*list, e) != 0) {
                        e = 0;
                        ret = 1;
                    } else {
                        internStarRec_PAL_free(e);
                        e = 0;
                    }
                }
            } else if (StarRec_LL_getNext(*list, &e) != 0) {
                e = 0;
                ret = 1;
            } else
                i++;
        }
    }
    return ret;
}
