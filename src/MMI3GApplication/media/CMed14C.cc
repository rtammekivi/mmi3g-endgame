/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

struct Sub087b1308 {
    char pad0[0xc0];
    char m_c0[0x78];
    int m_138;
    char pad13c[0x154 - 0x13c];
    int m_154;
    char pad158[0x16c - 0x158];
    int m_16c;
    char pad170[0x184 - 0x170];
    int m_184;
    int m_188;
    char pad18c[0x1b8 - 0x18c];
    int m_1b8;
    char m_1bc[1];
};

struct Self087b1308 {
    char pad0[52];
    Sub087b1308 *m_52;
    int m_56;
    int m_60;
};

struct Ev087b1308 {
    char pad0[28];
    unsigned m_28;
};

void a087b1308(Self087b1308 *self, int v, void *p) __asm__("FUN_087af614");
void b087b1308(Self087b1308 *self, void *p, int v) __asm__("FUN_087b0cdc");
void c087b1308(Self087b1308 *self, int v) __asm__("FUN_087aea38");

void f087b1308(Self087b1308 *self, Ev087b1308 *ev) __asm__("FUN_087b1308");

void f087b1308(Self087b1308 *self, Ev087b1308 *ev)
{
    if (self->m_60) {
        switch (ev->m_28) {
        case 0x80000004: {
            Sub087b1308 *p = self->m_52;
            int k = p->m_16c;
            int v = p->m_1b8;
            if (k == 2)
                a087b1308(self, v, p->m_1bc);
            break;
        }
        case 0xc0000008: {
            Sub087b1308 *p = self->m_52;
            b087b1308(self, p->m_c0, p->m_138 != 2);
            break;
        }
        case 0x80000000: {
            Sub087b1308 *p = self->m_52;
            int *x = &p->m_184;
            int *y = &p->m_188;
            if (p->m_154 == 2) {
                if (*x == 1) {
                    if (*y == 11)
                        c087b1308(self, 11);
                }
            }
            break;
        }
        }
    }
}
