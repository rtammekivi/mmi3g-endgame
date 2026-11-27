/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct GPhoneSrvOper {
    int code;
    int status;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct GPhoneSrv {
    char pad0[0x40bc];
    unsigned int regState;
    struct GPhoneSrvOper oper;
};

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");

int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state)
{
    struct GPhoneSrvOperIn op;
    int ret = 0;

    if (s == 0)
        return -9999;
    if (state > 6)
        ret = -201;
    else if (s->regState != state) {
        if (state == 0 || state == 2 || state == 3 || state == 6) {
            op.mccMnc[0] = 0;
            op.longName[0] = 0;
            op.shortName[0] = 0;
            op.code = s->oper.code;
            GPhoneSrv_SetOperator(s, &op);
        }
        s->regState = state;
        GPhoneSrv_NotifyParam(s, 12);
    }
    return ret;
}
