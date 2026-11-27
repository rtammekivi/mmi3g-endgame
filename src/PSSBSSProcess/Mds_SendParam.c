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
    char data[48];
};

struct MdsPair {
    int f0;
    struct GPhonePair pair;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1bc - 0x8];
    struct MdsPair p1bc;
    char pad1c8[0x58c - 0x1c8];
    int f58c;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");

void Mds_SendParam(struct Mds *h, unsigned int type) __asm__("FUN_081787b4");

void Mds_SendParam(struct Mds *h, unsigned int type)
{
    struct GPhoneParam p;

    StarRec_PAL_memset(&p, 0, sizeof p);
    p.type = type;
    switch (type) {
    case 26:
        p.u.pair = h->p1bc.pair;
        break;
    case 32:
        p.u.val = h->f58c;
        break;
    default:
        p.type = 33;
        break;
    }
    if (p.type <= 32)
        GPhoneSrv_SendParam(h->srv, &p);
}
