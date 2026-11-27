/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    int f0;
    char name[0x1a0 - 4];
};

struct MCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int count;
    struct MCtrl_inst *inst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int MCtrl_GetInstByName(struct MCtrl *m, const char *name, struct MCtrl_inst **out) __asm__("FUN_08229d14");

extern const char msg_badName[] __asm__("s_08390da4");
extern const char msg_badOut[] __asm__("s_08390ddc");

int MCtrl_GetInstByName(struct MCtrl *m, const char *name, struct MCtrl_inst **out)
{
    int ret = 1;
    unsigned int i = 0;

    if (m != 0) {
        if (name == 0)
            CDispatcher_SendError2Router(m->owner, msg_badName);
        else if (out == 0)
            CDispatcher_SendError2Router(m->owner, msg_badOut);
        else {
            *out = 0;
            for (; i < m->count; i++) {
                if (StarRec_PAL_strcmp(m->inst[i].name, name) == 0) {
                    *out = &m->inst[i];
                    ret = 0;
                    i = m->count;
                }
            }
        }
    }
    return ret;
}
