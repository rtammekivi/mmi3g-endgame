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
    void *pullvCardEntryResp;
    char pad1FC[0x234 - 0x1fc];
    struct BssPbapCall setPhoneBook;
    char pad240[0x268 - 0x240];
    struct BssMsg setPhoneBookMsg;
    char pad270[0xd24 - 0x270];
};

struct BssPbap {
    void *owner;
    int pad[4];
    struct BssPbapInst *insts;
};

extern const char s_name[] __asm__("s_08371be0");
extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");

int BssPbap_ArgsInvalid(void *a, void *b) __asm__("FUN_081bc368");
int BssPbap_SessionInvalid(void *inst, void *s, int id) __asm__("FUN_081bc380");
int BssPbap_GetHandle(struct BssPbap *inst, void *gcf, int *out) __asm__("FUN_081bc3a4");
int BssPbap_StrDup(const char *s, char **out, unsigned int *len) __asm__("FUN_081bc3fc");
int BssPbap_SendGCFResp2(struct BssPbap *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081bc46c");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbap_WT_CB_SetPhoneBook(void *arg) __asm__("FUN_081bd1b4");

int BssPbap_GCF_CB_SetPhoneBook(struct BssPbap *p, void *req) __asm__("FUN_081bc4dc");

int BssPbap_GCF_CB_SetPhoneBook(struct BssPbap *p, void *req)
{
    int ret = 0;
    int sent = 0;
    void *resp = 0;
    int handle = 0;
    const char *name = 0;

    if (BssPbap_ArgsInvalid(p, req) != 0 || BssPbap_SessionInvalid(p, req, 1) != 0
        || GCFStruct_CreateRespHeader(req, &resp) != 0)
        ret = 1;
    else if (BssPbap_GetHandle(p, req, &handle) == 0 && GCFStruct_GetString(req, s_name, &name) == 0) {
        struct BssPbapInst *inst = &p->insts[handle - 1];

        if (inst->opened != 0 && inst->io != 0 && inst->connected != 0 && inst->setPhoneBook.resp == 0
            && inst->closeResp == 0 && inst->connectResp == 0 && inst->disconnectResp == 0
            && inst->abortResp == 0 && inst->pullPhoneBookResp == 0 && inst->pullvCardListingResp == 0
            && inst->pullvCardEntryResp == 0) {
            struct BssPbapCall *c = &inst->setPhoneBook;

            inst->setPhoneBook.resp = resp;
            if (BssPbap_StrDup(name, &c->buf, &c->len) == 0) {
                c->buf = 0;
                c->len = 0;
            } else {
                struct BssMsg *msg = &inst->setPhoneBookMsg;

                msg->arg = inst;
                msg->fn = BssPbap_WT_CB_SetPhoneBook;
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
