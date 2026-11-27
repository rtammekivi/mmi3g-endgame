/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    unsigned int type;
    int pad4;
    int seq;
    const char **src;
    const char **dst;
};

struct RespEntry {
    struct GCFStruct *resp;
    int id;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int ResponseMgr_CompareResp(struct RespEntry *e, struct GCFStruct *key) __asm__("FUN_0813f05c");

int ResponseMgr_CompareResp(struct RespEntry *e, struct GCFStruct *key)
{
    const char *addr = 0;

    if (e == 0 || key == 0)
        return -1;
    switch (key->type) {
    case 1:
    case 3:
        addr = *key->src;
        break;
    case 2:
        addr = *key->dst;
        break;
    }
    if (e->resp->seq != key->seq)
        return -1;
    return StarRec_PAL_strcmp(*e->resp->dst, addr) == 0 ? 0 : -1;
}
