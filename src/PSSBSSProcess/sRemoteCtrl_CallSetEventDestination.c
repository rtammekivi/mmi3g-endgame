/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct GcfSrv {
    void *owner;
    char pad4[0x30 - 4];
    char *eventDest;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(struct GcfMsg *msg, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(struct GcfMsg *msg, const char *name, char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RemoteCtrl_SendGCFResp(struct GcfSrv *c, void *gcf, const char *ident, const char *value) __asm__("FUN_080fd4f0");
int sRemoteCtrl_CallSetEventDestination(void *handle, struct GcfMsg *msg) __asm__("FUN_080fe440");

extern const char str_bthsResultOk[] __asm__("s_082ece0c");
extern const char str_bthsResultParamError[] __asm__("s_082ecf3c");
extern const char str_result[] __asm__("s_082ecca4");
extern const char str_destination[] __asm__("s_082ecee0");
extern const char msg_sedInvalid[] __asm__("s_082ece1c");
extern const char msg_sedType[] __asm__("s_082ece54");
extern const char msg_sedRespHeader[] __asm__("s_082ece94");
extern const char msg_sedGetString[] __asm__("s_082eceec");
extern const char msg_sedCalloc[] __asm__("s_082ecf58");
extern const char msg_sedStrcpy[] __asm__("s_082ecf9c");
extern const char msg_sedSendResp[] __asm__("s_082ecfe0");

int sRemoteCtrl_CallSetEventDestination(void *handle, struct GcfMsg *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    char *dest = 0;
    void *resp = 0;
    const char *result = str_bthsResultOk;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_sedInvalid);
            failed = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(c->owner, msg_sedType);
            failed = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_sedRespHeader);
                failed = 1;
            } else if (GCFStruct_GetString(msg, str_destination, &dest) != 0) {
                CDispatcher_SendError2Router(c->owner, msg_sedGetString);
                result = str_bthsResultParamError;
            } else {
                internStarRec_PAL_free(c->eventDest);
                c->eventDest = 0;
                if (*dest != 0) {
                    c->eventDest = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                    if (c->eventDest == 0) {
                        CDispatcher_SendError2Router(c->owner, msg_sedCalloc);
                        failed = 1;
                    } else if (StarRec_PAL_strcpy(c->eventDest, dest) == 0) {
                        CDispatcher_SendError2Router(c->owner, msg_sedStrcpy);
                        failed = 1;
                    }
                }
            }
            if (failed == 0) {
                if (RemoteCtrl_SendGCFResp(c, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(c->owner, msg_sedSendResp);
                    GCFStruct_FreeGCFStruct(resp);
                    internStarRec_PAL_free(c->eventDest);
                    c->eventDest = 0;
                    failed = 1;
                }
            } else {
                if (c->eventDest != 0) {
                    internStarRec_PAL_free(c->eventDest);
                    c->eventDest = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return failed;
}
