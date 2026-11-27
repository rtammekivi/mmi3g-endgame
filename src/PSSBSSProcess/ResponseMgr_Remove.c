/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ResponseMgr {
    void *list;
    void *mutex;
};

struct RespEntry {
    void *resp;
    int id;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_LL_search(void *list, void *item, void *key, int (*cmp)(struct RespEntry *, void *)) __asm__("FUN_08047fe4");
int StarRec_LL_remove(void *list, void *item) __asm__("FUN_08046710");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int ResponseMgr_CompareResp(struct RespEntry *e, void *key) __asm__("FUN_0813f05c");
int ResponseMgr_Remove(struct ResponseMgr *m, void *resp) __asm__("FUN_0813efc4");

int ResponseMgr_Remove(struct ResponseMgr *m, void *resp)
{
    int err = 0;
    struct RespEntry *e = 0;
    int r;

    if (m == 0 || resp == 0)
        err = 2;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        err = 1;
    else {
        r = StarRec_LL_search(m->list, &e, resp, ResponseMgr_CompareResp);
        if (r == 3)
            err = 3;
        else if (r == 0) {
            if (StarRec_LL_remove(m->list, e) == 0) {
                internStarRec_PAL_free(e);
                e = 0;
            } else
                err = 1;
        } else
            err = 1;
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            err = 1;
    }
    return err;
}
