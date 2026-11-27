/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char key_first[] __asm__("s_0829232c");
extern const char key_second[] __asm__("s_08292570");

struct DDReq {
    const char *second;
    int first;
};

int sDD_BssPBFTPDisconnect_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_080891a0");

int sDD_BssPBFTPDisconnect_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_first, pReq->first) != 0)
        ret = 1;
    else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_second, pReq->second) != 0)
        ret = 1;
    return ret;
}
