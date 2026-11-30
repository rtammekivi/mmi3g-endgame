/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dsdk_item {
    int (*release)(void *arg);
    void *arg;
};

int StarRec_LL_isEmpty(void *list, int *empty) __asm__("FUN_08047628");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_LL_removeFirst(void *list) __asm__("FUN_08046d4c");

int dsdk_ClearList(void **list) __asm__("FUN_080903a4");

int dsdk_ClearList(void **list)
{
    int ret = 0;
    int done = 0;
    struct dsdk_item *item = 0;

    if (list == 0)
        ret = 3;
    else {
        do {
            if (StarRec_LL_isEmpty(*list, &done) != 0) {
                done = 1;
                ret = 1;
            } else if (done == 0) {
                item = 0;
                if (StarRec_LL_getFirst(*list, &item) != 0) {
                    done = 1;
                    ret = 1;
                } else {
                    if (item->release != 0 && item->release(item->arg) == 0) {
                        done = 1;
                        ret = 1;
                    }
                    if (ret == 0) {
                        internStarRec_PAL_free(item);
                        if (StarRec_LL_removeFirst(*list) != 0) {
                            done = 1;
                            ret = 1;
                        }
                    }
                }
            } else
                break;
        } while (done == 0);
    }
    return ret;
}
