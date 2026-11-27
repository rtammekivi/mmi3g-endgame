/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneChan {
    int handle;
    char *data;
    int len;
    int pos;
    int callId;
    int pending;
};

struct sPhone {
    void *owner;
    char pad04[0x20 - 0x04];
    struct sPhoneChan chan[8];
    int closing;
    char pade4[0xc64 - 0xe4];
    void *codecMgr;
    char padc68[0xedc - 0xc68];
    const char *codec;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int sPhone_Write_Call(struct sPhone *p, int handle, const char *codec, const char *data) __asm__("FUN_081312e8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_WriteFunc(void *handle, const void *buf, int size, int idx) __asm__("FUN_081313f0");

extern const char msg_wrInvalid[] __asm__("s_0832822c");
extern const char msg_wrCalloc[] __asm__("s_08328254");
extern const char msg_wrEncode[] __asm__("s_08328288");
extern const char msg_wrCall[] __asm__("s_083282c0");

int sPhone_WriteFunc(void *handle, const void *buf, int size, int idx)
{
    struct sPhone *p = 0;
    int ret = 0;
    int outLen = 0;
    char *out = 0;

    if (handle == 0)
        ret = -1;
    else {
        p = handle;
        if (buf == 0) {
            CDispatcher_SendError2Router(p->owner, msg_wrInvalid);
            ret = -1;
        } else if (p->closing != 0)
            ret = -1;
        else {
            if (StarRec_StrCodecMgrEncode(p->codecMgr, p->codec, buf, size, 0, &outLen) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wrEncode);
                ret = -1;
            } else if ((out = internStarRec_PAL_calloc(outLen, 1)) == 0) {
                CDispatcher_SendError2Router(p->owner, msg_wrCalloc);
                ret = -1;
            } else if (StarRec_StrCodecMgrEncode(p->codecMgr, p->codec, buf, size, out, &outLen) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wrEncode);
                ret = -1;
            } else if (sPhone_Write_Call(p, p->chan[idx].handle, p->codec, out) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_wrCall);
                ret = -1;
            } else {
                ret = size;
                internStarRec_PAL_free(out);
                out = 0;
            }
            if (ret < 0) {
                if (out != 0)
                    internStarRec_PAL_free(out);
            }
        }
    }
    return ret;
}
