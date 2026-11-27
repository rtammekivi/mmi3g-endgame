/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x1ec - 0x04];
    struct BssGapCall passkey;
    char passkeyBuf[20];
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_pk_clear[] __asm__("s_0835e468");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_pk_invalid[] __asm__("s_0835e47c");
extern const char s_pk_stop[] __asm__("s_0835e4a0");
extern const char s_pk_common[] __asm__("s_0835e4cc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespPasskeySet(const char *error) __asm__("FUN_081aa960");

int BssGap_RespPasskeySet(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    StarRec_PAL_strcpy(g->passkeyBuf, s_pk_clear);
    if (g->passkey.call == 0)
        CDispatcher_SendError2Router(g->owner, s_pk_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->passkey.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_pk_stop);
    else if (BssGap_RespCommon(&bssgap.passkey, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_pk_common);
    else
        ok = 1;
    return ok;
}
