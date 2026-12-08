/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Q {
    char m_pad[0xfc];
    int m_fc;
    char m_pad2[0x964 - 0x100];
    int m_964;
};
struct S {
    char m_pad[4];
    Q *m_4;
    char m_pad2[4];
    char *m_c;
};
char *h0835d288(char *p) __asm__("FUN_084ec308");
int k0835d288(char *p) __asm__("FUN_0809e6ec");
char *a0835d288(char *p) __asm__("FUN_084ec448");
char *b0835d288(char *p) __asm__("FUN_084ec2cc");
void m0835d288(char *p) __asm__("FUN_08c666fc");
void n0835d288(char *p) __asm__("FUN_08c6d43a");

void f0835d288(S *self) __asm__("FUN_0835d288");
void f0835d288(S *self)
{
    int b = k0835d288(h0835d288(self->m_c) + 0x1a8);
    int c = self->m_4->m_fc;
    if (c) {
        m0835d288(a0835d288(self->m_c));
        n0835d288(a0835d288(self->m_c));
        self->m_4->m_964 = b;
    } else {
        m0835d288(b0835d288(self->m_c));
        n0835d288(b0835d288(self->m_c));
        self->m_4->m_964 = c;
    }
}
