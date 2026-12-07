/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S08791b90 {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
};
struct M08791b90 {
    char m_0[28];
    unsigned m_28;
};
void h08791b90a(S08791b90 *s) __asm__("FUN_08791ac4");
void h08791b90b(S08791b90 *s) __asm__("FUN_08790d50");
void h08791b90c(S08791b90 *s) __asm__("FUN_0879118c");
void f08791b90(S08791b90 *self, M08791b90 *m) __asm__("FUN_08791b90");

void f08791b90(S08791b90 *self, M08791b90 *m)
{
    if (self->v4()) {
        switch (m->m_28) {
        case 0xc000000a:
            h08791b90c(self);
            break;
        case 0x80000001:
            h08791b90a(self);
            break;
        case 0xc0000003:
            h08791b90b(self);
            break;
        }
    }
}
