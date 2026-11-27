/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    int f0;
    char name[0x16c - 4];
    int handle;
    char pad170[0x1a0 - 0x170];
};

struct MCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int count;
    struct MCtrl_inst *inst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sMCtrl_GetInstBySvcHandle(struct MCtrl *m, const char *name, int handle, struct MCtrl_inst **out) __asm__("FUN_08229fdc");

extern const char msg_badOut[] __asm__("s_08390f64");

int sMCtrl_GetInstBySvcHandle(struct MCtrl *m, const char *name, int handle, struct MCtrl_inst **out)
{
    unsigned int i = 0;
    int ret = 1;

    if (m != 0) {
        if (out == 0)
            CDispatcher_SendError2Router(m->owner, msg_badOut);
        else {
            *out = 0;
            for (; i < m->count; i++) {
                if (m->inst[i].handle == handle) {
                    *out = &m->inst[i];
                    i = m->count;
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
