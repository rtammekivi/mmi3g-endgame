/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SimService {
    void *owner;
    char pad4[0x68 - 4];
    int opened;
    int ready;
    char pad70[0x8c - 0x70];
    char client[0x6f8 - 0x8c];
    int state;
};

struct SimService_Msg {
    int type;
    char pad4[0x14 - 4];
    const char *event;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetString(void *msg, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *msg, const char *key, const char **value) __asm__("FUN_08048620");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int SIMClient_continue(void *client, int mode, char *state) __asm__("FUN_0815eb34");
int SIMClient_disconnect(void *client, int mode) __asm__("FUN_0815ea50");

extern const char msg_invalidMsg[] __asm__("s_0834f980");
extern const char msg_invalidType[] __asm__("s_0834fbf8");
extern const char msg_notOpened[] __asm__("s_0834fc30");
extern const char str_evSimap[] __asm__("s_0834fc68");
extern const char str_state[] __asm__("s_0834fc78");
extern const char msg_getState[] __asm__("s_0834fc80");
extern const char msg_calloc[] __asm__("s_0834fcc4");
extern const char msg_strcpy[] __asm__("s_0834fd00");
extern const char msg_continue[] __asm__("s_0834fd3c");
extern const char str_evSimState[] __asm__("s_0834e5f4");
extern const char str_simState[] __asm__("s_0834fd78");
extern const char msg_getSimState[] __asm__("s_0834fd84");
extern const char str_ready[] __asm__("s_0834fdcc");
extern const char str_noSim[] __asm__("s_0834fde4");
extern const char msg_disconnect[] __asm__("s_0834fdfc");
extern const char msg_ignored[] __asm__("s_0834fe3c");

int sSimService_EventCallback(struct SimService *h, struct SimService_Msg *msg) __asm__("FUN_08156d80");

static inline int sSimService_HandleSimAPEvnt(struct SimService *h, struct SimService_Msg *msg)
{
    const char *state = 0;
    int ret = 0;
    char *p;

    if (GCFStruct_GetString(msg, str_state, &state) != 0) {
        CDispatcher_SendError2Router(h->owner, msg_getState);
        ret = 1;
    } else if ((p = internStarRec_PAL_calloc(StarRec_PAL_strlen(state) + 1, 1)) == 0) {
        CDispatcher_SendError2Router(h->owner, msg_calloc);
        ret = 1;
    } else {
        if (StarRec_PAL_strcpy(p, state) == 0) {
            CDispatcher_SendError2Router(h->owner, msg_strcpy);
            ret = 1;
        } else if (SIMClient_continue(h->client, 2, p) != 0) {
            CDispatcher_SendError2Router(h->owner, msg_continue);
            ret = 1;
        }
        internStarRec_PAL_free(p);
    }
    return ret;
}

static inline int sSimService_HnSimstateEvent(struct SimService *h, struct SimService_Msg *msg)
{
    const char *simState = 0;
    int ret = 0;

    if (GCFStruct_GetIdentifier(msg, str_simState, &simState) != 0) {
        CDispatcher_SendError2Router(h->owner, msg_getSimState);
        ret = 1;
    } else if (StarRec_PAL_strcmp(simState, str_ready) == 0)
        h->ready = 1;
    else if (h->ready != 0) {
        if (StarRec_PAL_strcmp(simState, str_noSim) == 0 && h->state == 2) {
            if (SIMClient_disconnect(h->client, 1) != 0)
                CDispatcher_SendInfo2Router(h->owner, msg_disconnect);
            h->ready = 0;
        }
        h->ready = 0;
    }
    return ret;
}

int sSimService_EventCallback(struct SimService *handle, struct SimService_Msg *msg)
{
    int ret = 0;
    struct SimService *h = 0;

    if (handle == 0)
        ret = 1;
    else if (h = handle, msg == 0) {
        CDispatcher_SendError2Router(handle->owner, msg_invalidMsg);
        ret = 1;
    } else if (msg->type != 4) {
        CDispatcher_SendError2Router(h->owner, msg_invalidType);
        ret = 1;
    } else if (h->opened == 0)
        CDispatcher_SendInfo2Router(h->owner, msg_notOpened);
    else if (StarRec_PAL_strcmp(msg->event, str_evSimap) == 0)
        ret = sSimService_HandleSimAPEvnt(h, msg);
    else if (StarRec_PAL_strcmp(msg->event, str_evSimState) == 0)
        ret = sSimService_HnSimstateEvent(h, msg);
    else
        CDispatcher_SendInfo2Router(h->owner, msg_ignored);
    return ret;
}
