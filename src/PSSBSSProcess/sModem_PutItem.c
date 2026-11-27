/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum GCFMsgType {
    GCF_MSG_NONE,
    GCF_MSG_CALL
};

struct GCFStruct {
    enum GCFMsgType type;
    int pad4;
    int id;
    void *src;
    void *dst;
};

struct Modem {
    void *owner;
    void *info;
    char name[64];
    void *strArray;
    const char *codecName;
    void *codecMgr;
    char readName[64];
    char writeName[64];
    void *resp;
    int handle;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrEncode(void *mgr, const char *codec, const void *data, int len, char *out, int *outLen) __asm__("FUN_08049244");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIntFV(void *gcf, const char *name, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern int modem_msgId __asm__("d_083b7075+3423");

extern const char msg_encode[] __asm__("s_08353600");
extern const char msg_calloc[] __asm__("s_0835362c");
extern const char msg_encode2[] __asm__("s_08353650");
extern const char msg_init[] __asm__("s_0835367c");
extern const char msg_addDst[] __asm__("s_0835369c");
extern const char msg_addSrc[] __asm__("s_083536c4");
extern const char str_handle[] __asm__("s_08353050");
extern const char str_codec[] __asm__("s_083536f4");
extern const char msg_appendInt[] __asm__("s_083536fc");
extern const char str_data[] __asm__("s_0835372c");
extern const char msg_appendData[] __asm__("s_08353734");
extern const char msg_send[] __asm__("s_08353768");

int sModem_PutItem(struct Modem *m, char *item, int cr) __asm__("FUN_081655c4");

int sModem_PutItem(struct Modem *m, char *item, int cr)
{
    int ret = 0;
    int encLen;
    struct GCFStruct *gcf;
    int len;
    char *buf;

    if (item == 0)
        ret = -1;
    else if (*item != 0) {
        gcf = 0;
        encLen = 0;
        len = StarRec_PAL_strlen(item);
        if (cr != 0) {
            item[len] = '\r';
            len++;
        }
        if (StarRec_StrCodecMgrEncode(m->codecMgr, m->codecName, item, len, 0, &encLen) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_encode);
            ret = -1;
        } else if ((buf = internStarRec_PAL_calloc(encLen, 1)) == 0) {
            CDispatcher_SendError2Router(m->owner, msg_calloc);
            ret = -1;
        } else if (StarRec_StrCodecMgrEncode(m->codecMgr, m->codecName, item, len, buf, &encLen) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_encode2);
            ret = -1;
        } else if (GCFStruct_Init(&gcf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_init);
            ret = -1;
        } else if (GCFStruct_AddGCFAddr(&gcf->dst, m->writeName) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_addDst);
            ret = -1;
        } else if (GCFStruct_AddGCFAddr(&gcf->src, m->name) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_addSrc);
            ret = -1;
        } else {
            gcf->id = modem_msgId++;
            gcf->type = GCF_MSG_CALL;
            if (GCFStruct_AppendIntFV(gcf, str_handle, m->handle) != 0
                || GCFStruct_AppendIdentFV(gcf, str_codec, m->codecName) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_appendInt);
                ret = -1;
            } else if (GCFStruct_AppendStringFV(gcf, str_data, buf) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_appendData);
                ret = -1;
            } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                CDispatcher_SendError2Router(m->owner, msg_send);
                ret = -1;
            }
            if (buf != 0)
                internStarRec_PAL_free(buf);
        }
    }
    return ret;
}
