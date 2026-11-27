/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <string.h>

struct MCtrl_params {
    char *name;
    char *version;
};

struct MCtrl_inst {
    int handle;
    char name[0x40];
    int type;
    char pad48[0x154 - 0x48];
    int a2dpState;
    int a2dpStreaming;
    int avrcpState;
    int f160;
    int f164;
    int f168;
    int f16c;
    int f170;
    char pad174[0x188 - 0x174];
    int f188;
    char addr[0x1a0 - 0x18c];
};

struct MCtrl {
    void *owner;
    struct MCtrl_params *params;
    int f08;
    int f0c;
    int count;
    struct MCtrl_inst *inst;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    char *f2c;
};

int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void MCtrlDump(struct MCtrl *m) __asm__("FUN_0822a9c8");

extern const char fmt_ctrl[] __asm__("s_08392004");
extern const char fmt_params[] __asm__("s_08392078");
extern const char fmt_paramsNull[] __asm__("s_083920a0");
extern const char fmt_inst[] __asm__("s_083920c4");
extern const char fmt_status[] __asm__("s_0839210c");

void MCtrlDump(struct MCtrl *m)
{
    char buf[512] = "";
    int i;

    if (m == 0)
        return;
    StarRec_PAL_sprintf(buf, fmt_ctrl, m->owner, m->params, m->f08, m->f0c, m->count, m->inst,
                        m->f18, m->f1c, m->f20, m->f24, m->f28, m->f2c);
    CDispatcher_SendWarning2Router(m->owner, buf);
    if (m->params != 0)
        StarRec_PAL_sprintf(buf, fmt_params, m->params->name, m->params->version);
    else
        StarRec_PAL_sprintf(buf, fmt_paramsNull);
    CDispatcher_SendWarning2Router(m->owner, buf);
    if (m->inst == 0)
        return;
    for (i = 0; i < m->count; i++) {
        StarRec_PAL_sprintf(buf, fmt_inst, i, m->inst[i].handle, m->inst[i].name, m->inst[i].type,
                            m->inst[i].f164, m->inst[i].f168, m->inst[i].f16c, m->inst[i].f170,
                            m->inst[i].f188, m->inst[i].addr);
        CDispatcher_SendWarning2Router(m->owner, buf);
        StarRec_PAL_sprintf(buf, fmt_status, i, m->inst[i].a2dpState, m->inst[i].a2dpStreaming,
                            m->inst[i].avrcpState, m->inst[i].f160);
        CDispatcher_SendWarning2Router(m->owner, buf);
    }
}
