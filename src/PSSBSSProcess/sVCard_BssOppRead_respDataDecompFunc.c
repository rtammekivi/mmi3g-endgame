/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard_readResp {
    void *owner;
    int *pOrder;
    int error;
    char **ppData;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int ReadError_fromStr(const char *s, int *out) __asm__("FUN_0804ff08");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");

extern const char msg_badGcf[] __asm__("s_082465a4");
extern const char key_error[] __asm__("s_082465f0");
extern const char msg_error[] __asm__("s_082465f8");
extern const char msg_errorId[] __asm__("s_08246658");
extern const char key_order[] __asm__("s_082466b0");
extern const char msg_order[] __asm__("s_082466b8");
extern const char key_data[] __asm__("s_08246714");
extern const char msg_data[] __asm__("s_0824671c");
extern const char msg_malloc[] __asm__("s_08246774");

int sVCard_BssOppRead_respDataDecompFunc(void *pRespGCFStruct, struct VCard_readResp *pResp) __asm__("FUN_0804f560");

int sVCard_BssOppRead_respDataDecompFunc(void *pRespGCFStruct, struct VCard_readResp *pResp)
{
    int ret = 0;
    unsigned int len;
    int busy;
    const char *ident = 0;
    const char *data = 0;
    int *order = 0;

    asm ("" : "=r" (busy));
    if (pResp == 0)
        ret = 2;
    else if (pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_error);
    } else if (ReadError_fromStr(ident, &pResp->error) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_errorId);
    } else if (pResp->error == 0) {
        if (GCFStruct_GetInteger(pRespGCFStruct, key_order, &order) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_order);
        } else if (GCFStruct_GetString(pRespGCFStruct, key_data, &data) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_data);
        } else {
            len = StarRec_PAL_strlen(data) + 1;
            *pResp->pOrder = *order;
            *pResp->ppData = internStarRec_PAL_malloc(len);
            if (*pResp->ppData == 0) {
                ret = 1;
                CDispatcher_SendError2Router(pResp->owner, msg_malloc);
            } else {
                StarRec_PAL_memset(*pResp->ppData, 0, len);
                StarRec_PAL_strcpy(*pResp->ppData, data);
            }
        }
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
