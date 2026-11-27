/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

struct obex_l2cfg {
    int f0;
    int f4;
    unsigned short f8;
    unsigned short fa;
    unsigned char fc;
    char padd;
    unsigned short fe;
};

struct obex_glob {
    char pad0[0x38];
    int f38;
    int f3c;
    unsigned short f40;
    unsigned short f42;
    unsigned char f44;
    char pad45;
    unsigned short f46;
};

extern struct obex_glob obex_glob __asm__("d_083d545c");
extern unsigned short obex_linkMtu __asm__("d_083d549e");
unsigned char obex_feature(int n) __asm__("FUN_081f12cc");
int obex_l2Config(struct obex_acl **acl, struct obex_dev *dev, struct obex_l2cfg *cfg) __asm__("FUN_081f2428");
int obex_l2Default(struct obex_acl **acl, struct obex_dev *dev, int flags) __asm__("FUN_081f2568");

int obex_linkSetup(struct obex_acl **acl, struct obex_dev *dev, unsigned char mode) __asm__("FUN_081e72a8");

int obex_linkSetup(struct obex_acl **acl, struct obex_dev *dev, unsigned char mode)
{
    struct obex_l2cfg cfg;

    if ((unsigned char)(mode - 2) <= 2) {
        cfg.f0 = 8000;
        cfg.f4 = 8000;
        if ((unsigned char)(mode - 2) <= 1)
            cfg.f8 = 7;
        else
            cfg.f8 = 10;
        cfg.fa = obex_linkMtu;
        cfg.fc = 1;
        cfg.fe = 0;
        if (obex_feature(1) & 8)
            cfg.fe |= 1;
        if (obex_feature(1) & 16)
            cfg.fe |= 2;
        if (obex_feature(1) & 32)
            cfg.fe |= 4;
        if ((signed char)obex_feature(3) < 0)
            cfg.fe |= 8;
        if (mode == 2 && (obex_feature(5) & 32))
            cfg.fe |= 72;
    } else if (mode == 5 && (signed char)obex_feature(3) < 0) {
        cfg.f0 = obex_glob.f38;
        cfg.f4 = obex_glob.f3c;
        cfg.fa = obex_glob.f42;
        cfg.f8 = obex_glob.f40;
        cfg.fc = obex_glob.f44;
        cfg.fe = obex_glob.f46;
    } else
        goto dflt;
    return obex_l2Config(acl, dev, &cfg);
dflt:
    return obex_l2Default(acl, dev, 0xe0);
}
