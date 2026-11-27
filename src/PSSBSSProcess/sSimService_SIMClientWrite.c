/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sSimService {
    void *owner;
    char pad04[0x20];
    int writeHandle;
    char pad28[0x08];
    const char *writeDst;
    char pad34[0x4c];
    void *codecMgr;
    const char *codec;
};

int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int sSimService_SendWriteCall(struct sSimService *s, int handle, const char *dst, const char *data) __asm__("FUN_08156720");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalidParam[] __asm__("s_0834fb00");
extern const char msg_callocFailed[] __asm__("s_0834fb34");
extern const char msg_encodeFailed[] __asm__("s_0834fb70");
extern const char msg_writeCallFailed[] __asm__("s_0834fbb4");

int sSimService_SIMClientWrite(struct sSimService *s, const char *data, int len) __asm__("FUN_08156c8c");

int sSimService_SIMClientWrite(struct sSimService *handle, const char *data, int len)
{
    struct sSimService *s = 0;
    int ret = 0;
    char *buf = 0;
    int outLen = 0;

    if (handle == 0)
        ret = -1;
    else if (s = handle, data == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidParam);
        ret = -1;
    } else {
        if (StarRec_StrCodecMgrEncode(s->codecMgr, s->codec, data, len, 0, &outLen) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_encodeFailed);
            ret = -1;
        } else if ((buf = internStarRec_PAL_calloc(outLen, 1)) == 0) {
            CDispatcher_SendError2Router(s->owner, msg_callocFailed);
            ret = -1;
        } else if (StarRec_StrCodecMgrEncode(s->codecMgr, s->codec, data, len, buf, &outLen) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_encodeFailed);
            ret = -1;
        } else if (sSimService_SendWriteCall(s, s->writeHandle, s->writeDst, buf) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_writeCallFailed);
            ret = -1;
        } else {
            ret = len;
            internStarRec_PAL_free(buf);
            buf = 0;
        }
        if (ret < 0) {
            if (buf != 0)
                internStarRec_PAL_free(buf);
        }
    }
    return ret;
}
