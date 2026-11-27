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
    char pad0[0x40c0];
    struct GPhoneSrvOper oper;
    char pad40f4[0x4254 - 0x40f4];
    char operName[27];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneSrv_LookupOperName(char *name, const char *mccMnc) __asm__("FUN_0816233c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void GPhoneSrv_NotifyParam(struct GPhoneSrv *s, int type) __asm__("FUN_0815ad10");

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in)
{
    struct GPhoneSrvOper op;
    int ret = 0;

    if (s == 0)
        return -9999;
    if (in == 0)
        ret = -201;
    else {
        if (in->mccMnc[0] == 0 && in->longName[0] == 0 && in->shortName[0] == 0) {
            StarRec_PAL_memset(&op, 0, sizeof(op));
            op.code = in->code;
            op.status = 0;
        } else {
            StarRec_PAL_strncpy(op.mccMnc, in->mccMnc, 8);
            StarRec_PAL_strncpy(op.longName, in->longName, 27);
            StarRec_PAL_strncpy(op.shortName, in->shortName, 9);
            op.code = in->code;
            op.status = 3;
            if (op.mccMnc[0] != 0 && op.longName[0] == 0) {
                GPhoneSrv_LookupOperName(s->operName, op.mccMnc);
                StarRec_PAL_strncpy(op.longName, s->operName, 27);
            }
        }
        if (s->oper.status != op.status || s->oper.code != op.code
            || StarRec_PAL_strcmp(s->oper.mccMnc, op.mccMnc) != 0
            || StarRec_PAL_strcmp(s->oper.longName, op.longName) != 0
            || StarRec_PAL_strcmp(s->oper.shortName, op.shortName) != 0) {
            memcpy(&s->oper, &op, sizeof(op));
            GPhoneSrv_NotifyParam(s, 10);
        }
    }
    return ret;
}
