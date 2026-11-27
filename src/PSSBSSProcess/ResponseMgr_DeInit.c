/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ResponseMgr {
    void *list;
    void *mutex;
};

int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_removeFirst(void *list) __asm__("FUN_08046d4c");
int StarRec_LL_deInit(void *list) __asm__("FUN_08046be0");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int ResponseMgr_DeInit(struct ResponseMgr **pp) __asm__("FUN_0813ecf0");

int ResponseMgr_DeInit(struct ResponseMgr **pp)
{
    int err = 0;
    void *item = 0;
    struct ResponseMgr *m;
    int r;

    if (pp != 0 && (m = *pp) != 0) {
        if (m->list != 0) {
            do {
                r = StarRec_LL_getFirst(m->list, &item);
                if (r != 0) {
                    if (r != 3)
                        err = 1;
                } else {
                    internStarRec_PAL_free(item);
                    item = (void *)r;
                    if (StarRec_LL_removeFirst(m->list) != 0)
                        err = 1;
                }
            } while (r == 0 && err == 0);
            if (StarRec_LL_deInit(m) != 0)
                err = 1;
        }
        if (m->mutex != 0 && StarRec_PAL_MutexDeInit(&m->mutex) != 0)
            err = 1;
        internStarRec_PAL_free(m);
    }
    return err;
}
