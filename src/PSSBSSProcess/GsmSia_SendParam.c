/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhonePair {
    int a;
    int b;
};

struct GPhoneParam {
    unsigned int type;
    union {
        int val;
        struct GPhonePair pair;
    } u;
    char name[40];
    int f34;
    int f38;
};

struct GsmSiaReg {
    char pad0[0x14];
    struct GPhonePair pair;
};

struct GsmSiaOper {
    char pad0[0x10];
    int val;
    struct GPhonePair pair;
    char name[40];
    int f44;
    int f48;
};

struct GsmSia {
    unsigned int f0;
    struct GPhoneSrv *srv;
    char pad8[0x2bc - 0x8];
    struct GsmSiaReg reg;
    char pad2d8[0xc7c - 0x2d8];
    struct GsmSiaOper oper;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");

void GsmSia_SendParam(struct GsmSia *h, unsigned int type) __asm__("FUN_0817d324");

void GsmSia_SendParam(struct GsmSia *h, unsigned int type)
{
    struct GPhoneParam p;
    struct GPhoneParam *pp = &p;
    struct GsmSia *g = h;

    StarRec_PAL_memset(pp, 0, sizeof p);
    pp->type = type;
    switch (type) {
    case 29:
        pp->u.val = g->oper.val;
        break;
    case 30:
        p.u.pair.a = g->oper.pair.a;
        p.u.pair.b = g->oper.pair.b;
        StarRec_PAL_strncpy(p.name, g->oper.name, sizeof p.name);
        p.f34 = g->oper.f44;
        break;
    case 31:
        pp->u.val = g->oper.f48;
        break;
    case 26:
        p.u.pair = g->reg.pair;
        break;
    default:
        pp->type = 33;
        break;
    }
    if (p.type <= 32)
        GPhoneSrv_SendParam(h->srv, &p);
}
