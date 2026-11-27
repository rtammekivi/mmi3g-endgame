/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define PHONE_EVENTS ((const char *const *)0x083b1600)

struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe8 - 0x04];
    char *eventDest;
    char padec[0xf90 - 0xec];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_SetEventDestinationCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08125b68");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char id_result[] __asm__("s_08318674");
extern const char id_destination[] __asm__("s_0831da58");
extern const char msg_sedInvalid[] __asm__("s_0831d998");
extern const char msg_sedType[] __asm__("s_0831d9d0");
extern const char msg_sedRespHeader[] __asm__("s_0831da0c");
extern const char msg_sedGetString[] __asm__("s_0831da64");
extern const char msg_sedDeRegister[] __asm__("s_0831dab4");
extern const char msg_sedRegister[] __asm__("s_0831db00");
extern const char msg_sedCalloc[] __asm__("s_0831db48");
extern const char msg_sedStrcpy[] __asm__("s_0831db8c");
extern const char msg_sedResp[] __asm__("s_0831dbd0");

int sPhone_SetEventDestinationCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    const char *dest = 0;
    void *resp = 0;
    const char *const *ev;
    struct sPhone *p;
    int rc;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_sedInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_sedType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sedRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_destination, &dest) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_sedGetString);
                result = res_paramError;
            } else {
                if (p->eventDest != 0) {
                    for (ev = PHONE_EVENTS; *ev != 0 && err == 0; ev++) {
                        rc = EventMgr_DeRegisterEvent(p->eventMgr, *ev, p->eventDest);
                        if (rc != 0 && rc != 3 && rc != 4) {
                            err = 1;
                            CDispatcher_SendError2Router(p->owner, msg_sedDeRegister);
                        }
                    }
                }
                if (*dest != 0) {
                    for (ev = PHONE_EVENTS; *ev != 0 && err == 0; ev++) {
                        if (EventMgr_RegisterEvent(p->eventMgr, *ev, dest) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(p->owner, msg_sedRegister);
                        }
                    }
                }
                internStarRec_PAL_free(p->eventDest);
                p->eventDest = 0;
                if (*dest != 0) {
                    p->eventDest = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                    if (p->eventDest == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_sedCalloc);
                        err = 1;
                    } else if (StarRec_PAL_strcpy(p->eventDest, dest) == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_sedStrcpy);
                        err = 1;
                    }
                }
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_sedResp);
                    GCFStruct_FreeGCFStruct(resp);
                    internStarRec_PAL_free(p->eventDest);
                    p->eventDest = 0;
                    err = 1;
                }
            } else {
                if (p->eventDest != 0) {
                    internStarRec_PAL_free(p->eventDest);
                    p->eventDest = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return err;
}
