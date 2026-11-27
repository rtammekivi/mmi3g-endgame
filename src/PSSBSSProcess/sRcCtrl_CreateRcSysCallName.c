/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int sRcCtrl_CreateRcSysCallName(struct RcCtrl *rc, const char *rcName, const char *sysCallName, char **ppName) __asm__("FUN_081037d4");

extern const char msg_crnRcName[] __asm__("s_082f23f8");
extern const char msg_crnSysCallName[] __asm__("s_082f2434");
extern const char msg_crnPpName[] __asm__("s_082f2474");
extern const char msg_crnPName[] __asm__("s_082f24c0");
extern const char msg_crnCalloc[] __asm__("s_082f250c");

int sRcCtrl_CreateRcSysCallName(struct RcCtrl *rc, const char *rcName, const char *sysCallName, char **ppName)
{
    int failed = 0;
    unsigned int len;

    if (rc == 0) {
        failed = 1;
    } else if (rcName == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_crnRcName);
    } else if (sysCallName == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_crnSysCallName);
    } else if (ppName == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_crnPpName);
    } else if (*ppName != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_crnPName);
    } else {
        len = StarRec_PAL_strlen(rcName);
        len += StarRec_PAL_strlen(sysCallName);
        if ((*ppName = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            failed = 1;
            CDispatcher_SendError2Router(rc->owner, msg_crnCalloc);
        } else {
            **ppName = failed;
            StarRec_PAL_strcpy(*ppName, rcName);
            StarRec_PAL_strcat(*ppName, sysCallName);
        }
    }
    return failed;
}
