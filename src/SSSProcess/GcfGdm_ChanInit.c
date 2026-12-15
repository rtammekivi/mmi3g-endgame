/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
struct GdmChan {
    int f0;
    int f4;
    int f8;
    int f12;
    void *ctx;
};

int GcfGdm_GetQueue(void *ctx, void **queue) __asm__("FUN_0804e610");
int GcfGdm_GetReplyQueue(void *ctx, void **queue) __asm__("FUN_0804e6b4");
int GcfGdm_SetState(void *ctx, int state) __asm__("FUN_0804e120");
unsigned int StarRec_PAL_strlen(const char *s);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int StarRec_PAL_strcmp(const char *a, const char *b);
int MsgQueue_SendMsg(void *queue, void *msg, int prio);
int MsgQueue_ReceiveMsg(void *queue, char **msg);

extern const char str_stateInit[] __asm__("s_0811bcf0");
extern const char str_stateInitDone[] __asm__("s_0811bd08");

int GcfGdm_ChanInit(struct GdmChan *c, int state) __asm__("FUN_0804bba0");

int GcfGdm_ChanInit(struct GdmChan *c, int state)
{
    int ret = 0;
    void *queue = 0;
    void *reply = 0;
    char *answer = 0;
    void *ctx;
    unsigned int n;
    char *msg;

    if (c == 0) {
        ret = 1;
    } else {
        ctx = c->ctx;
        if (GcfGdm_GetQueue(ctx, &queue) != 0)
            ret = 4;
        if (GcfGdm_GetReplyQueue(ctx, &reply) != 0) {
            ret = 4;
        } else {
            n = StarRec_PAL_strlen(str_stateInit) + 1;
            msg = internStarRec_PAL_malloc(n);
            if (msg == 0 || StarRec_PAL_strncpy(msg, str_stateInit, n) == 0
                || MsgQueue_SendMsg(queue, msg, 0xff) != 0 || MsgQueue_ReceiveMsg(reply, &answer) != 0
                || StarRec_PAL_strcmp(str_stateInitDone, answer) != 0)
                ret = 4;
            else
                GcfGdm_SetState(ctx, state);
            internStarRec_PAL_free(answer);
            answer = 0;
        }
    }
    return ret;
}
