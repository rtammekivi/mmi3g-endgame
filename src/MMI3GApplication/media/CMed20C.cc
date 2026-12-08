/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4E56dC1Ev=0x0918c44c _ZN4E56dD1Ev=0x0918c478 _ZGVZ9f0879d924P6Cls56dPKxE5empty=0x09cf93d0 _ZZ9f0879d924P6Cls56dPKxE5empty=0x09cf93d8 atexit=0x0804bfac __tcf_0=0x0879d54c */
#pragma interface
#include "CHBString.h"

struct E56d {
    E56d();
    ~E56d();
    long long m_0;
    long long m_key;
    int m_10;
    CHBString m_14;
    CHBString m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
};

struct L56d {
    int m_count;
};

struct Hold56d {
    char m_pad[100];
    L56d m_list;
    char m_pad2[0xf8 - 104];
    int m_f8;
};

struct Cls56d {
    char m_pad[60];
    Hold56d *m_3c;
};

extern const char s0879d924[] __asm__("s_095fff1c");
E56d *at0879d924(L56d *l, int i) __asm__("FUN_0876eeec");
E56d *f0879d924(Cls56d *self, const long long *key) __asm__("FUN_0879d924");

E56d *f0879d924(Cls56d *self, const long long *key)
{
    Hold56d *h = self->m_3c;
    if (h->m_f8 == 2) {
        L56d *list = &h->m_list;
        for (int i = 0; i < list->m_count; i++)
            if (at0879d924(list, i)->m_key == *key) {
                E56d *r = at0879d924(list, i);
                __asm__("" : "+r"(r));
                return r;
            }
    }
    static E56d empty;
    empty.m_30 = 4;
    empty.m_20 = 0;
    empty.m_24 = 0;
    empty.m_28 = 0;
    empty.m_2c = 0;
    empty.m_0 = 0;
    empty.m_key = *key;
    empty.m_10 = 10;
    empty.m_14 = s0879d924;
    empty.m_18 = s0879d924;
    empty.m_1c = 0;
    return &empty;
}
