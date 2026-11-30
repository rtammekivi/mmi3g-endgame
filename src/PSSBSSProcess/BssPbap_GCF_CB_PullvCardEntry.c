/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssPbapCall {
    void *resp;
    unsigned int len;
    char *buf;
};

struct BssPbapEntry {
    void *resp;
    unsigned int len;
    char *buf;
    char pad0c[0x15 - 0x0c];
    unsigned char filter[8];
    unsigned char format;
};

struct BssPbapInst {
    struct BssPbap *self;
    int id;
    int opened;
    int connected;
    void *io;
    char pad14[0x54 - 0x14];
    void *closeResp;
    char pad58[0x90 - 0x58];
    void *connectResp;
    char pad94[0xcc - 0x94];
    void *disconnectResp;
    char padD0[0x108 - 0xd0];
    void *abortResp;
    char pad10C[0x180 - 0x10c];
    void *pullPhoneBookResp;
    char pad184[0x1bc - 0x184];
    void *pullvCardListingResp;
    char pad1C0[0x1f8 - 0x1c0];
    struct BssPbapEntry pullvCardEntry;
    char pad218[0x22c - 0x218];
    struct BssMsg pullvCardEntryMsg;
    void *setPhoneBookResp;
    char pad238[0xd24 - 0x238];
};

struct BssPbap {
    void *owner;
    int pad[4];
    struct BssPbapInst *insts;
};

extern const char s_name[] __asm__("s_08371be0");
extern const char s_filter[] __asm__("s_08373058");
extern const char s_format[] __asm__("s_08373060");
extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");

int BssPbap_ArgsInvalid(void *a, void *b) __asm__("FUN_081bc368");
int BssPbap_SessionInvalid(void *inst, void *s, int id) __asm__("FUN_081bc380");
int BssPbap_GetHandle(struct BssPbap *inst, void *gcf, int *out) __asm__("FUN_081bc3a4");
int BssPbap_StrDup(const char *s, char **out, unsigned int *len) __asm__("FUN_081bc3fc");
int BssPbap_SendGCFResp2(struct BssPbap *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081bc46c");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
unsigned char BssPbap_HexToUint64(const char *s, void *out) __asm__("FUN_081bd748");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int BssPbap_FormatFromStr(const char *s, unsigned char *out) __asm__("FUN_081be210");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbap_WT_CB_PullvCardEntry(void *arg) __asm__("FUN_081bd10c");

int BssPbap_GCF_CB_PullvCardEntry(struct BssPbap *p, void *req) __asm__("FUN_081be27c");

int BssPbap_GCF_CB_PullvCardEntry(struct BssPbap *p, void *req)
{
    int ret = 0;
    int sent = 0;
    void *resp = 0;
    int handle = 0;
    const char *name = 0;
    const char *filter = 0;
    const char *format = 0;

    if (BssPbap_ArgsInvalid(p, req) != 0 || BssPbap_SessionInvalid(p, req, 1) != 0
        || GCFStruct_CreateRespHeader(req, &resp) != 0)
        ret = 1;
    else if (BssPbap_GetHandle(p, req, &handle) == 0 && GCFStruct_GetString(req, s_name, &name) == 0
             && GCFStruct_GetString(req, s_filter, &filter) == 0
             && GCFStruct_GetIdentifier(req, s_format, &format) == 0) {
        struct BssPbapInst *inst = &p->insts[handle - 1];

        if (inst->opened != 0 && inst->io != 0 && inst->connected != 0 && inst->pullvCardEntry.resp == 0
            && inst->closeResp == 0 && inst->connectResp == 0 && inst->disconnectResp == 0
            && inst->abortResp == 0 && inst->pullPhoneBookResp == 0 && inst->pullvCardListingResp == 0
            && inst->setPhoneBookResp == 0) {
            struct BssPbapEntry *c = &inst->pullvCardEntry;

            inst->pullvCardEntry.resp = resp;
            if (BssPbap_HexToUint64(filter, c->filter) == 0)
                StarRec_PAL_memset(c->filter, 0, 8);
            if (BssPbap_FormatFromStr(format, &c->format) == 0)
                c->format = 0;
            if (BssPbap_StrDup(name, &c->buf, &c->len) == 0) {
                c->buf = 0;
                c->len = 0;
            } else {
                struct BssMsg *msg = &inst->pullvCardEntryMsg;

                msg->arg = inst;
                msg->fn = BssPbap_WT_CB_PullvCardEntry;
                if (BSS_SendMsg(msg) == 0) {
                    internStarRec_PAL_free(c->buf);
                    c->buf = 0;
                    c->len = 0;
                } else
                    sent = 1;
            }
        }
    }
    if ((resp != 0) & !sent) {
        ret = BssPbap_SendGCFResp2(p, resp, s_result, s_errorDefault);
        resp = 0;
    }
    return ret;
}
