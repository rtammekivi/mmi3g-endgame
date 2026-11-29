/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

extern const char msg_noInst[] __asm__("s_082d93f8");
extern const char msg_noFunc[] __asm__("s_082d943c");
extern const char msg_noOut[] __asm__("s_082d947c");
extern const char msg_calloc[] __asm__("s_082d94c0");
extern const char msg_strcpy[] __asm__("s_082d9510");
extern const char msg_strcat[] __asm__("s_082d955c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");

int sDataAccess_Build_SyscallName(struct DataAccess *m, const char *inst, const char *func, char **const out) __asm__("FUN_080ba504");

int sDataAccess_Build_SyscallName(struct DataAccess *m, const char *inst, const char *func, char **const out)
{
    int ret = 0;
    char *name;

    if (m == 0)
        ;
    else if (m->owner == 0)
        ret = 1;
    else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noInst);
    } else if (func == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noFunc);
    } else if (out == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noOut);
    } else {
        name = internStarRec_PAL_calloc(StarRec_PAL_strlen(inst) + StarRec_PAL_strlen(func) + 1, 1);
        if (name == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_calloc);
        } else if (StarRec_PAL_strcpy(name, inst) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_strcpy);
        } else if (StarRec_PAL_strcat(name, func) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_strcat);
        } else
            *out = name;
    }
    return ret;
}
