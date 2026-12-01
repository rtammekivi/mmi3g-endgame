/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GRemoteCtrl;
struct RcssEnum;

struct RcMsg {
    char pad0[0x0c];
    char **name;
};

struct RcssSrv {
    void *owner;
    char pad4[0x38 - 4];
    char *server;
    char pad3c[0xbc - 0x3c];
    struct RcssG {
        void *f0;
        struct GRemoteCtrl *grc;
    } g;
};

struct RcssResp {
    const char *a;
    const char *name;
    int (*fn)(struct RcssSrv *s, struct RcMsg *msg);
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(struct RcMsg *gcf, const char *ident, char **value) __asm__("FUN_08048620");
int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int GRemoteCtrl_SetCmd(struct GRemoteCtrl *grc, unsigned int cmd, int start) __asm__("FUN_0810742c");
int GRemote_onSendResp(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074d0");

extern const struct RcssResp rcssResps[] __asm__("d_083b0208");
extern const struct RcssEnum rcssResults[] __asm__("d_08304478");
extern const char msg_hrNull[] __asm__("s_082f5a1c");
extern const char msg_hrNotRegistered[] __asm__("s_082f5a40");
extern const char msg_hrNotBths[] __asm__("s_082f5a94");
extern const char msg_rrInvalid[] __asm__("s_082f5ae0");
extern const char s_result[] __asm__("s_082f5b0c");
extern const char msg_rrGetIdentifier[] __asm__("s_082f5b14");
extern const char s_paramError[] __asm__("s_082f5884");
extern const char s_ok[] __asm__("s_082f582c");

int RcssMsgHandleResp(struct RcssSrv *s, struct RcMsg *msg) __asm__("FUN_08107da0");

int RcssMsgHandleResp(struct RcssSrv *s, struct RcMsg *msg)
{
    int ret = 3;
    int ok = 0;
    char name[52];
    const struct RcssResp *t;
    unsigned int n;

    if (s == 0)
        return 1;
    if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_hrNull);
        return 1;
    }
    if (s->server == 0) {
        CDispatcher_SendInfo2Router(s->owner, msg_hrNotRegistered);
        return 0;
    }
    n = StarRec_PAL_strlen(s->server);
    if (StarRec_PAL_strncmp(*msg->name, s->server, n) != 0) {
        CDispatcher_SendInfo2Router(s->owner, msg_hrNotBths);
        return 0;
    }
    StarRec_PAL_strcpy(name, *msg->name + n);
    for (t = rcssResps; t->a != 0 || t->name != 0 || t->fn != 0; t++) {
        if (t->name != 0 && StarRec_PAL_strcmp(name, t->name) == 0) {
            if (t->fn != 0)
                ret = t->fn(s, msg);
            if (ret == 0)
                ok = 1;
            break;
        }
    }
    if (ret != 1) {
        struct RcssG *g = &s->g;
        if (GRemoteCtrl_SetCmd(g->grc, 0, 0) == 2) {
            int rok = 1;
            char *res = 0;
            int val;
            int rr;
            if (s == 0) {
                rok = 0;
            } else if (msg == 0) {
                CDispatcher_SendError2Router(s->owner, msg_rrInvalid);
                rok = 0;
            } else {
                if (GCFStruct_GetIdentifier(msg, s_result, &res) != 0) {
                    rok = 0;
                    CDispatcher_SendError2Router(s->owner, msg_rrGetIdentifier);
                    res = (char *)s_paramError;
                }
                if (rok == 0) {
                    val = rok;
                } else {
                    if (res == 0)
                        res = (char *)s_ok;
                    val = RcssEnum_ToValue(rcssResults, res);
                }
                GRemote_onSendResp(g->grc, 95, &val, 1);
            }
            rr = rok ? 3 : 0;
            __asm__ ("" : "+r"(rr));
            if (rr != 3) {
                ok = 1;
                GRemote_onSendResp(s->g.grc, 96, 0, 1);
            }
        }
    }
    return ok;
}
