/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

struct obex_l2req {
    char pad0[0x24];
    unsigned char f24;
    char pad25[7];
    int f2c;
    int f30;
    unsigned short f34;
    unsigned short f36;
    unsigned char f38;
    char pad39;
    unsigned short f3a;
};

struct obex_glob {
    char pad0[0x35];
    unsigned char f35;
    char pad36[2];
    int f38;
    int f3c;
    unsigned short f40;
    unsigned short f42;
    unsigned char f44;
    char pad45;
    unsigned short f46;
};

extern struct obex_glob obex_glob __asm__("d_083d545c");
extern char obex_l2Owner[] __asm__("d_083d547c");
unsigned char obex_feature(int n) __asm__("FUN_081f12cc");
int obex_l2Accept(struct obex_l2req *r, void *owner) __asm__("FUN_081f2858");

int obex_linkAccept(struct obex_l2req *r) __asm__("FUN_081e73d8");

int obex_linkAccept(struct obex_l2req *r)
{
    if (r->f24 == 2) {
        if (obex_glob.f35 != 5) {
            r->f2c = 8000;
            r->f30 = 8000;
            r->f34 = 0xffff;
            r->f38 = 0xff;
            r->f36 = obex_glob.f42;
            if (obex_glob.f35 == 1)
                r->f3a = 7;
            else {
                r->f3a = 0;
                if (obex_feature(1) & 8)
                    r->f3a |= 1;
                if (obex_feature(1) & 16)
                    r->f3a |= 2;
                if (obex_feature(1) & 32)
                    r->f3a |= 4;
                if ((signed char)obex_feature(3) < 0)
                    r->f3a |= 8;
                if (obex_glob.f35 == 2 && (obex_feature(5) & 32))
                    r->f3a |= 72;
            }
        } else {
            r->f2c = obex_glob.f38;
            r->f30 = obex_glob.f3c;
            r->f34 = obex_glob.f40;
            r->f36 = obex_glob.f42;
            r->f3a = obex_glob.f46;
            r->f38 = obex_glob.f44;
        }
    }
    return obex_l2Accept(r, obex_l2Owner);
}
