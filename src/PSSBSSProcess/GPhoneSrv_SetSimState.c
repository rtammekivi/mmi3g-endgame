/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct GPhoneSrv {
    char pad0[0x40a8];
    unsigned int simState;
};

int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam18(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae58");
int GPhoneSrv_SetParam14(struct GPhoneSrv *s, int a, int b) __asm__("FUN_0815afac");
int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");

int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state)
{
    struct GPhoneSrvOperIn op;
    int ret = 0;
    int i;

    if (s == 0)
        return -9999;
    if (state > 6)
        ret = -201;
    else if (s->simState != state) {
        if (state == 3 || state == 6) {
            op.mccMnc[0] = 0;
            op.longName[0] = 0;
            op.shortName[0] = 0;
            op.code = 4;
            GPhoneSrv_SetParam7(s, 0);
            GPhoneSrv_SetParam17(s, 0);
            GPhoneSrv_SetParam18(s, 0);
            GPhoneSrv_SetParam14(s, -1, -1);
            GPhoneSrv_SetParam15(s, -1);
            GPhoneSrv_SetOperator(s, &op);
            GPhoneSrv_SetRegState(s, 4);
            for (i = 7; i != 0; i--)
                GPhoneSrv_SetLineState(s, i, 0);
            GPhoneSrv_SyncLines(s);
        }
        s->simState = state;
        GPhoneSrv_NotifyParam(s, 11);
    }
    return ret;
}
