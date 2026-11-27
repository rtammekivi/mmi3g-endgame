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
int StarRec_LL_search(void *list, void *item, void *key, int (*cmp)(struct RespEntry *, int *)) __asm__("FUN_08047fe4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int ResponseMgr_CompareJobID(struct RespEntry *e, int *key) __asm__("FUN_0813f0b8");
int ResponseMgr_GetRespStruct(struct ResponseMgr *m, int id, void **resp) __asm__("FUN_0813ef38");

int ResponseMgr_GetRespStruct(struct ResponseMgr *m, int id, void **resp)
{
    int err = 0;
    struct RespEntry *e = 0;
    int r;

    if (m == 0 || id == 0 || resp == 0)
        err = 2;
    else if (StarRec_PAL_MutexWait(m->mutex) != 0)
        err = 1;
    else {
        r = StarRec_LL_search(m->list, &e, &id, ResponseMgr_CompareJobID);
        if (r == 3)
            err = 3;
        else if (r == 0)
            *resp = e->resp;
        else
            err = 1;
        if (StarRec_PAL_MutexSignal(m->mutex) != 0)
            err = 1;
    }
    return err;
}
