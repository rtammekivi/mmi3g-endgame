/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_SvcCompParams {
    char *name;
    char *version;
};

struct PCtrl_ServiceData {
    int type;
    char *name;
    char *value;
};

struct PCtrl_Inst {
    int f0;
    char name[0x40];
    int f44;
    char pad48[0x54 - 0x48];
    char phoneName[0x20];
    char phoneAddr[0x20];
    char f94[0x20];
    int modem;
    int fb8;
    int hfp[3];
    int spp[3];
    int sap;
    int nad;
    int fdc;
    int fe0;
    int dun;
    int fe8;
    int fec;
    int sim[2];
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108[4];
    int f118[4];
    int f128;
    int f12c;
    int f130;
    int f134;
    char addr[0x14];
};

struct PCtrl {
    void *owner;
    struct PCtrl_SvcCompParams *params;
    struct PCtrl_ServiceData *serviceData;
    int f0c;
    int f10;
    int count;
    struct PCtrl_Inst *inst;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void PCtrlDump(struct PCtrl *pc) __asm__("FUN_081414bc");

extern const char str_empty[] __asm__("d_08337437+1");
extern const char fmt_ctrl[] __asm__("s_08337638");
extern const char fmt_params[] __asm__("s_083376b8");
extern const char fmt_paramsNull[] __asm__("s_083376e0");
extern const char fmt_service[] __asm__("s_08337704");
extern const char fmt_inst[] __asm__("s_08337744");
extern const char fmt_status[] __asm__("s_083377b8");

void PCtrlDump(struct PCtrl *pc)
{
    char buf[512];
    struct PCtrl_ServiceData *sd;
    int idx;
    int i;

    buf[0] = str_empty[0];
    memset(buf + 1, 0, sizeof(buf) - 1);
    if (pc == 0)
        return;
    StarRec_PAL_sprintf(buf, fmt_ctrl, pc->owner, pc->params, pc->serviceData, pc->f0c, pc->f10, pc->count,
                        pc->inst, pc->f1c, pc->f20, pc->f24, pc->f28, pc->f2c, pc->f30);
    CDispatcher_SendInfo2Router(pc->owner, buf);
    if (pc->params != 0)
        StarRec_PAL_sprintf(buf, fmt_params, pc->params->name, pc->params->version);
    else
        StarRec_PAL_sprintf(buf, fmt_paramsNull);
    CDispatcher_SendInfo2Router(pc->owner, buf);
    if (pc->serviceData != 0) {
        sd = pc->serviceData;
        idx = 0;
        do {
            if (sd->type != 0) {
                StarRec_PAL_sprintf(buf, fmt_service, sd, idx, sd->type, sd->name, sd->value);
                CDispatcher_SendInfo2Router(pc->owner, buf);
                idx++;
                sd++;
            } else
                sd = 0;
        } while (sd != 0);
    }
    if (pc->inst == 0)
        return;
    for (i = 0; i < pc->count; i++) {
        StarRec_PAL_sprintf(buf, fmt_inst, i, pc->inst[i].f0, pc->inst[i].name, pc->inst[i].f44,
                            pc->inst[i].phoneAddr, pc->inst[i].phoneName, pc->inst[i].f94, pc->inst[i].modem,
                            pc->inst[i].fb8, pc->inst[i].f104, pc->inst[i].f128, pc->inst[i].f108[0],
                            pc->inst[i].f134, pc->inst[i].addr);
        CDispatcher_SendInfo2Router(pc->owner, buf);
        StarRec_PAL_sprintf(buf, fmt_status, i, pc->inst[i].hfp[0], pc->inst[i].hfp[1], pc->inst[i].hfp[2],
                            pc->inst[i].spp[0], pc->inst[i].spp[1], pc->inst[i].spp[2], pc->inst[i].sap,
                            pc->inst[i].nad, pc->inst[i].dun, pc->inst[i].sim[0], pc->inst[i].sim[1],
                            pc->inst[i].ff8);
        CDispatcher_SendInfo2Router(pc->owner, buf);
    }
}
