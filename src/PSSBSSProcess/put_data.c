/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct Dun {
    void *owner;
    char pad4[4];
    char addr[0x4c - 8];
    const char *codecName;
    void *codecMgr;
};

struct DunChannel {
    char pad0[0x44];
    char name[0x84 - 0x44];
    int handle;
    char pad88[4];
    int readId;
    int f90;
    void *txBuf;
    int txLen;
};

int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out,
                              unsigned int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern int dun_seq __asm__("d_083b7dd8");

extern const char msg_encode[] __asm__("s_08354e20");
extern const char msg_calloc[] __asm__("s_08354e44");
extern const char msg_encode2[] __asm__("s_08354e64");
extern const char msg_init[] __asm__("s_08354e90");
extern const char msg_addr[] __asm__("s_08354eac");
extern const char str_handle[] __asm__("s_083548ac");
extern const char str_codec[] __asm__("s_083548b4");
extern const char msg_append[] __asm__("s_08354ecc");
extern const char str_data[] __asm__("s_0835477c");
extern const char msg_appendData[] __asm__("s_08354eec");
extern const char msg_send[] __asm__("s_08354f14");

int put_data(struct Dun *m, struct DunChannel *c) __asm__("FUN_08166fe8");

int put_data(struct Dun *m, struct DunChannel *c)
{
    unsigned int len;
    struct GCFStruct *gcf = 0;
    int ret = 0;
    char *buf = 0;
    void *data;
    int n;

    len = 0;
    data = c->txBuf;
    n = c->txLen;

    if (StarRec_StrCodecMgrEncode(m->codecMgr, m->codecName, data, n, 0, &len) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_encode);
        ret = -1;
    } else if ((buf = internStarRec_PAL_calloc(len, 1)) == 0) {
        CDispatcher_SendError2Router(m->owner, msg_calloc);
        ret = -1;
    } else if (StarRec_StrCodecMgrEncode(m->codecMgr, m->codecName, data, n, buf, &len) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_encode2);
        ret = -1;
    }
    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_init);
        ret = -1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, c->name) != 0 || GCFStruct_AddGCFAddr(&gcf->src, m->addr) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_addr);
        ret = -1;
    } else {
        c->readId = dun_seq++;
        gcf->seq = c->readId;
        gcf->type = 1;
        if (GCFStruct_AppendIntFV(gcf, str_handle, c->handle) != 0 || GCFStruct_AppendIdentFV(gcf, str_codec, m->codecName) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_append);
            ret = -1;
        } else if (GCFStruct_AppendStringFV(gcf, str_data, buf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_appendData);
            ret = -1;
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_send);
            ret = -1;
        } else {
            if (data != 0) {
                internStarRec_PAL_free(data);
                c->txBuf = 0;
                c->txLen = 0;
            }
            c->f90 = 0;
        }
        if (ret < 0 && gcf != 0)
            GCFStruct_FreeGCFStruct(gcf);
        if (buf != 0)
            internStarRec_PAL_free(buf);
    }
    return ret;
}
