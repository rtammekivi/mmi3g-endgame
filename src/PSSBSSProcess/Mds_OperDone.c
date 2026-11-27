/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x5ac - 0x8];
    struct GPhoneSrvOperIn oper;
};

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
void Mds_ReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");

void Mds_OperDone(struct Mds *d, unsigned int status) __asm__("FUN_08178d38");

void Mds_OperDone(struct Mds *d, unsigned int status)
{
    if (status != 0) {
        d->oper.mccMnc[0] = 0;
        d->oper.longName[0] = 0;
        d->oper.shortName[0] = 0;
        d->oper.code = 4;
    }
    GPhoneSrv_SetOperator(d->srv, &d->oper);
    Mds_ReqDone(d, status);
}
