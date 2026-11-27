/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RespEntry {
    void *resp;
    int id;
};

int ResponseMgr_CompareJobID(struct RespEntry *e, int *key) __asm__("FUN_0813f0b8");

int ResponseMgr_CompareJobID(struct RespEntry *e, int *key)
{
    int ret = 0;

    int k;

    if (e == 0 || key == 0)
        ret = -1;
    else {
        k = *key;
        if (e->id != k)
            ret = -1;
    }
    return ret;
}
