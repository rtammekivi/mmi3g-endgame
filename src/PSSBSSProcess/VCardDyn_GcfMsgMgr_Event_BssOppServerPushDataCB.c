/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PDIStats {
    int f0;
    int f4;
    int count;
    int pad[3];
};

struct PDIParser {
    char pad00[0x0c];
    int (*ParseData)(void *obj, void *data, unsigned int len);
    int (*GetStatistics)(void *obj, struct PDIStats *st);
    char pad14[0x2c - 0x14];
    void *obj;
};

struct VCardDyn {
    void *owner;
    char pad04[0x20 - 0x04];
    struct PDIParser *parser;
    void *codec;
    unsigned int flags;
    char service[0x68 - 0x2c];
    int received;
    int invalid;
};

struct VCardDyn_pushDataEvt {
    struct VCardDyn *vc;
    int handle;
    char *data;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_StrCodecMgrDecode(void *mgr, const char *codec, const char *str, unsigned int len, void *out,
                              unsigned int *outLen) __asm__("FUN_08047a34");
int sVCardDyn_ParserDeInit(struct VCardDyn *vc) __asm__("FUN_0809bb4c");
int VCardDyn_BssOppServerContinue_Call(struct VCardDyn *v, int value) __asm__("FUN_080a01d0");
int VCardDyn_BssOppServerAbort_Call(struct VCardDyn *v, int value) __asm__("FUN_080a0384");
int VCardDyn_BssOppServerDisconnect_Call(struct VCardDyn *vc, int handle) __asm__("FUN_080a0538");
int VCard_ServiceDisconnect_Event(struct VCardDyn *vc, void *service) __asm__("FUN_0809f150");

extern const char msg_notOpened[] __asm__("s_082b6e1c");
extern const char msg_badData[] __asm__("s_082b6e88");
extern const char msg_ignored[] __asm__("s_082b6ed0");
extern const char msg_badEncoded[] __asm__("s_082b6f44");
extern const char msg_emptyData[] __asm__("s_082b6f84");
extern const char str_codecHex[] __asm__("s_082b6fd0");
extern const char msg_encode[] __asm__("s_082b6fdc");
extern const char msg_calloc[] __asm__("s_082b702c");
extern const char msg_decode[] __asm__("s_082b7074");
extern const char msg_parseInvalid[] __asm__("s_082b70c4");
extern const char msg_parseOther[] __asm__("s_082b711c");
extern const char msg_parseUnknown[] __asm__("s_082b7170");
extern const char msg_internal[] __asm__("s_082b71c0");
extern const char msg_invalidData[] __asm__("s_082b7244");
extern const char msg_continueAbort[] __asm__("s_082b72c4");
extern const char msg_continue[] __asm__("s_082b7374");
extern const char msg_abort[] __asm__("s_082b73d4");
extern const char msg_disconnect[] __asm__("s_082b7430");
extern const char msg_serviceDisconnect[] __asm__("s_082b7490");
extern const char msg_stats[] __asm__("s_082b74ec");
extern const char msg_deinit[] __asm__("s_082b7540");
extern const char msg_badState[] __asm__("s_082b7594");
extern const char msg_aborted[] __asm__("s_082b75cc");
extern const char msg_discarded[] __asm__("s_082b7628");

void VCardDyn_GcfMsgMgr_Event_BssOppServerPushDataCB(void *arg, int status) __asm__("FUN_0809d750");

static int sVCardDyn_ParserParseData(struct VCardDyn *const vc, const char *data)
{
    int ret = 1;
    unsigned int len = StarRec_PAL_strlen(data);
    unsigned int decLen;
    {
        register unsigned int z __asm__ ("r0") = 0;

        decLen = z;
    }
    char *buf = 0;

    if (vc == 0)
        ret = 4;
    else if (data == 0) {
        ret = 4;
        CDispatcher_SendError2Router(vc->owner, msg_badEncoded);
    } else if (len == 0)
        CDispatcher_SendError2Router(vc->owner, msg_emptyData);
    else {
        if (StarRec_StrCodecMgrDecode(vc->codec, str_codecHex, data, len, 0, &decLen) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_encode);
        } else if ((buf = internStarRec_PAL_calloc(1, decLen + 1)) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_calloc);
        } else if (StarRec_StrCodecMgrDecode(vc->codec, str_codecHex, data, len, buf, &decLen) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_decode);
        } else {
            switch (vc->parser->ParseData(vc->parser->obj, buf, decLen)) {
            case 0:
                break;
            case -1:
                ret = 9;
                CDispatcher_SendError2Router(vc->owner, msg_parseInvalid);
                break;
            case -2:
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_parseOther);
                break;
            default:
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_parseUnknown);
                break;
            }
        }
        if (buf != 0)
            internStarRec_PAL_free(buf);
    }
    return ret;
}

static void sVCardDyn_BssOppServerPushDataEvent(struct VCardDyn *const vc, int handle, char *data)
{
    struct PDIStats st;
    unsigned int state = 1;
    unsigned int mask;
    int ret;

    if (data == 0) {
        CDispatcher_SendError2Router(vc->owner, msg_badData);
        return;
    }
    if (vc->flags & (mask = 0x400)) {
        vc->invalid++;
        state = 3;
    }
    if (vc->flags & (mask = 0x800)) {
        CDispatcher_SendInfo2Router(vc->owner, msg_ignored);
        state = 0;
    }
    while (state != 0) {
        switch (state) {
        case 1:
            ret = sVCardDyn_ParserParseData(vc, data);
            if (ret == 1)
                state = 2;
            else if (ret != 9) {
                CDispatcher_SendError2Router(vc->owner, msg_internal);
                state = 4;
            } else {
                CDispatcher_SendError2Router(vc->owner, msg_invalidData);
                vc->invalid++;
                state = 3;
            }
            break;
        case 2:
            if (vc->flags & (mask = 0x2000)) {
                vc->flags |= 0x10;
                state = 6;
            } else if (vc->flags & (mask = 0x800))
                state = 5;
            else if (VCardDyn_BssOppServerContinue_Call(vc, handle) == 0)
                state = 0;
            else if (vc->flags & (mask = 0x1000)) {
                CDispatcher_SendError2Router(vc->owner, msg_continueAbort);
                state = 5;
            } else {
                CDispatcher_SendError2Router(vc->owner, msg_continue);
                state = 4;
            }
            break;
        case 3:
            if (VCardDyn_BssOppServerAbort_Call(vc, handle) == 0)
                state = 0;
            else {
                CDispatcher_SendError2Router(vc->owner, msg_abort);
                state = 4;
            }
            break;
        case 4:
            if (VCardDyn_BssOppServerDisconnect_Call(vc, handle) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_disconnect);
            if (VCard_ServiceDisconnect_Event(vc, vc->service) != 0)
                CDispatcher_SendError2Router(vc->owner, msg_serviceDisconnect);
            vc->flags |= 0x800;
            state = 5;
            break;
        case 5:
            if ((vc->flags & (mask = 0x200)) == 0)
                state = 0;
            else {
                if (vc->parser->GetStatistics(vc->parser->obj, &st) != 0)
                    CDispatcher_SendError2Router(vc->owner, msg_stats);
                else
                    vc->received += st.count;
                state = 6;
            }
            break;
        case 6:
            if ((vc->flags & (mask = 0x200)) == 0)
                state = 0;
            else {
                if (sVCardDyn_ParserDeInit(vc) != 1)
                    CDispatcher_SendError2Router(vc->owner, msg_deinit);
                else
                    vc->flags &= ~0x200;
                state = 0;
            }
            break;
        default:
            CDispatcher_SendError2Router(vc->owner, msg_badState);
            state = 0;
            break;
        }
    }
}

void VCardDyn_GcfMsgMgr_Event_BssOppServerPushDataCB(void *arg, int status)
{
    struct VCardDyn_pushDataEvt *evt = arg;

    if (evt == 0)
        return;
    if (evt->vc != 0) {
        if (status == 1) {
            if (!(evt->vc->flags & 1))
                CDispatcher_SendError2Router(evt->vc->owner, msg_notOpened);
            else
                sVCardDyn_BssOppServerPushDataEvent(evt->vc, evt->handle, evt->data);
        } else if (status == 2)
            CDispatcher_SendInfo2Router(evt->vc->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(evt->vc->owner, msg_discarded);
    }
    if (evt->data != 0)
        internStarRec_PAL_free(evt->data);
    internStarRec_PAL_free(evt);
}
