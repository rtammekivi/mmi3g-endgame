/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char key_first[] __asm__("s_08292570");
extern const char key_second[] __asm__("s_0829232c");

struct DDReq {
    const char *first;
    int second;
};

int sDD_BssPBFTPConnect_callDataComposeFunc(void *pCallGCFStruct, void *pData) __asm__("FUN_0808900c");

int sDD_BssPBFTPConnect_callDataComposeFunc(void *pCallGCFStruct, void *pData)
{
    struct DDReq *pReq = pData;
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pReq == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_first, pReq->first) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_second, pReq->second) != 0)
        ret = 1;
    return ret;
}
