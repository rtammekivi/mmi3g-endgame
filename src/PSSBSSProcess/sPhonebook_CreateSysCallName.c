/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");

extern const char msg_noPrefix[] __asm__("s_08252038");
extern const char msg_noSysCall[] __asm__("s_08252078");
extern const char msg_noComplete[] __asm__("s_082520b8");
extern const char msg_tooLong[] __asm__("s_08252100");

int sPhonebook_CreateSysCallName(struct PB *m, const char *pPrefix, const char *pSysCall, char *completeSysCall) __asm__("FUN_080587c4");

int sPhonebook_CreateSysCallName(struct PB *m, const char *pPrefix, const char *pSysCall, char *completeSysCall)
{
    int ret = 0;
    unsigned int len;

    if (m == 0)
        ret = 1;
    else if (pPrefix == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noPrefix);
    } else if (pSysCall == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noSysCall);
    } else if (completeSysCall == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noComplete);
    } else {
        len = StarRec_PAL_strlen(pPrefix);
        len += StarRec_PAL_strlen(pSysCall);
        if (len > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else {
            StarRec_PAL_strcpy(completeSysCall, pPrefix);
            StarRec_PAL_strcat(completeSysCall, pSysCall);
        }
    }
    return ret;
}
