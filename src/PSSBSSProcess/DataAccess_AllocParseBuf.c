/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0x48 - 0x04];
    void *strCodecMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DataAccess_StrCodecString(int codec, const char **out) __asm__("FUN_08062670");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const char *src, unsigned int srcLen, char *dst,
                              unsigned int *dstLen) __asm__("FUN_08047a34");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");

extern const char msg_badDataBuf[] __asm__("s_08266a80");
extern const char msg_badParseBuf[] __asm__("s_08266ab4");
extern const char msg_badParseLen[] __asm__("s_08266aec");
extern const char msg_codecFailed[] __asm__("s_08266b24");
extern const char msg_callocFailed[] __asm__("s_08266b74");
extern const char msg_encodeFailed[] __asm__("s_08266bbc");
extern const char msg_tooSmall[] __asm__("s_08266c0c");
extern const char msg_memcpyFailed[] __asm__("s_08266c48");

int DataAccess_AllocParseBuf(struct DataAccess *m, int codec, const char *pDataBuf, unsigned int len, char **ppParseBuf,
                             unsigned int *pParseLen) __asm__("FUN_080635d0");

int DataAccess_AllocParseBuf(struct DataAccess *m, int codec, const char *pDataBuf, unsigned int len, char **ppParseBuf,
                             unsigned int *pParseLen)
{
    int ret = 0;
    const char *codecStr = 0;
    unsigned int parseLen;
    char *buf = 0;

    parseLen = 0;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (pDataBuf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badDataBuf);
    } else if (ppParseBuf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badParseBuf);
    } else if (pParseLen == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badParseLen);
    } else if (DataAccess_StrCodecString(codec, &codecStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_codecFailed);
    } else if (StarRec_StrCodecMgrEncode(m->strCodecMgr, codecStr, pDataBuf, len, 0, &parseLen) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_encodeFailed);
    } else if ((buf = internStarRec_PAL_calloc(parseLen + 1, 1)) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_callocFailed);
    } else if (codec == 0) {
        if (StarRec_StrCodecMgrEncode(m->strCodecMgr, codecStr, pDataBuf, len, buf, &parseLen) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_encodeFailed);
        }
    } else if (len > parseLen) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_tooSmall);
    } else if (StarRec_PAL_memcpy(buf, pDataBuf, len) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_memcpyFailed);
    }
    if (ret != 0) {
        *ppParseBuf = 0;
        *pParseLen = 0;
        if (buf != 0)
            StarRec_PAL_MemFree(buf);
    } else {
        *ppParseBuf = buf;
        *pParseLen = parseLen;
    }
    return ret;
}
