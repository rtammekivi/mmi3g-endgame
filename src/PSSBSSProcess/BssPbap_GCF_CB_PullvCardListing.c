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

struct BssPbapList {
    void *resp;
    unsigned int len;
    char *buf;
    unsigned char order;
    char pad0d[3];
    char *value;
    unsigned char attr;
    char pad15[0x1e - 0x15];
    unsigned short maxCount;
    unsigned short startOffset;
    unsigned short f22;
    unsigned char f24;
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
    struct BssPbapList list;
    char pad1E4[0x1f0 - 0x1e4];
    struct BssMsg listMsg;
    void *pullvCardEntryResp;
    char pad1FC[0x234 - 0x1fc];
    void *setPhoneBookResp;
    char pad238[0xd24 - 0x238];
};

struct BssPbap {
    void *owner;
    int pad[4];
    struct BssPbapInst *insts;
};

extern const char s_name[] __asm__("s_08371be0");
extern const char s_maxCount[] __asm__("s_08373068");
extern const char s_startOffset[] __asm__("s_08373074");
extern const char s_order[] __asm__("s_08373080");
extern const char s_searchAttribute[] __asm__("s_08373088");
extern const char s_searchValue[] __asm__("s_08373098");
extern const char BSS_PBAP_ORDER_INDEX[] __asm__("s_083730a4");
extern const char BSS_PBAP_ORDER_NAME[] __asm__("s_083730bc");
extern const char BSS_PBAP_ORDER_SOUND[] __asm__("s_083730d0");
extern const char BSS_PBAP_SEARCH_NAME[] __asm__("s_083730e8");
extern const char BSS_PBAP_SEARCH_NUMBER[] __asm__("s_08373100");
extern const char BSS_PBAP_SEARCH_SOUND[] __asm__("s_08373118");
extern const char s_result[] __asm__("s_0837139c");
extern const char s_errorDefault[] __asm__("s_083713a4");

int BssPbap_ArgsInvalid(void *a, void *b) __asm__("FUN_081bc368");
int BssPbap_SessionInvalid(void *inst, void *s, int id) __asm__("FUN_081bc380");
int BssPbap_GetHandle(struct BssPbap *inst, void *gcf, int *out) __asm__("FUN_081bc3a4");
int BssPbap_StrDup(const char *s, char **out, unsigned int *len) __asm__("FUN_081bc3fc");
int BssPbap_SendGCFResp2(struct BssPbap *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081bc46c");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int BSS_SendMsg(struct BssMsg *msg) __asm__("FUN_081a8dfc");
void BssPbap_WT_CB_PullvCardListing(void *arg) __asm__("FUN_081bd068");

static inline int BssPbap_OrderFromStr(const char *s, unsigned char *out)
{
    int ok = 1;
    unsigned char v = 0;
    int have;

    if (s == 0)
        ok = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_ORDER_INDEX) == 0)
        v = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_ORDER_NAME) == 0)
        v = 1;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_ORDER_SOUND) == 0)
        v = 2;
    else
        ok = 0;
    have = out != 0;
    if (have & ok)
        *out = v;
    return ok;
}

static inline int BssPbap_SearchFromStr(const char *s, unsigned char *out)
{
    int ok = 1;
    unsigned char v = 0;
    int have;

    if (s == 0)
        ok = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_SEARCH_NAME) == 0)
        v = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_SEARCH_NUMBER) == 0)
        v = 1;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_SEARCH_SOUND) == 0)
        v = 2;
    else
        ok = 0;
    have = out != 0;
    if (have & ok)
        *out = v;
    return ok;
}

int BssPbap_GCF_CB_PullvCardListing(struct BssPbap *p, void *req) __asm__("FUN_081be6f8");

int BssPbap_GCF_CB_PullvCardListing(struct BssPbap *p, void *req)
{
    int ret = 0;
    struct BssPbap *self = p;
    void *resp = 0;
    int sent = 0;
    int handle = 0;
    const char *name = 0;
    const char *order = 0;
    const char *searchAttribute = 0;
    const char *searchValue = 0;
    int *maxCount = 0;
    int *startOffset = 0;

    if (BssPbap_ArgsInvalid(self, req) != 0) {
        ret = 1;
        goto out;
    }
    if (BssPbap_SessionInvalid(self, req, 1) != 0)
        ret = 1;
    else if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        ret = 1;
    else if (BssPbap_GetHandle(self, req, &handle) == 0 && GCFStruct_GetString(req, s_name, &name) == 0
             && GCFStruct_GetInteger(req, s_maxCount, &maxCount) == 0
             && GCFStruct_GetInteger(req, s_startOffset, &startOffset) == 0
             && GCFStruct_GetIdentifier(req, s_order, &order) == 0
             && GCFStruct_GetIdentifier(req, s_searchAttribute, &searchAttribute) == 0
             && GCFStruct_GetString(req, s_searchValue, &searchValue) == 0) {
        struct BssPbapInst *inst = &self->insts[handle - 1];

        if (inst->opened != 0 && inst->io != 0 && inst->connected != 0 && inst->list.resp == 0
            && inst->closeResp == 0 && inst->connectResp == 0 && inst->disconnectResp == 0
            && inst->abortResp == 0 && inst->pullPhoneBookResp == 0 && inst->pullvCardEntryResp == 0 && inst->setPhoneBookResp == 0) {
            struct BssPbapList *c = &inst->list;

            inst->list.resp = resp;
            if (*maxCount <= 0xffff)
                c->maxCount = *maxCount;
            else
                c->maxCount = 0;
            if (*startOffset <= 0xffff)
                c->startOffset = *startOffset;
            else
                c->startOffset = 0;
            if (BssPbap_OrderFromStr(order, &c->order) == 0)
                c->order = 0;
            if (BssPbap_SearchFromStr(searchAttribute, &c->attr) == 0)
                c->attr = 0;
            if (BssPbap_StrDup(searchValue, &c->value, 0) == 0)
                c->value = 0;
            c->f22 = 0;
            c->f24 = 0;
            if (BssPbap_StrDup(name, &c->buf, &c->len) == 0) {
                internStarRec_PAL_free(c->value);
                c->value = 0;
                c->buf = 0;
                c->len = 0;
            } else {
                struct BssMsg *msg = &inst->listMsg;

                msg->arg = inst;
                msg->fn = BssPbap_WT_CB_PullvCardListing;
                if (BSS_SendMsg(msg) == 0) {
                    internStarRec_PAL_free(c->value);
                    c->value = 0;
                    internStarRec_PAL_free(c->buf);
                    c->buf = 0;
                    c->len = 0;
                } else
                    sent = 1;
            }
        }
    }
out:
    if ((resp != 0) & !sent) {
        ret = BssPbap_SendGCFResp2(self, resp, s_result, s_errorDefault);
        resp = 0;
    }
    return ret;
}
