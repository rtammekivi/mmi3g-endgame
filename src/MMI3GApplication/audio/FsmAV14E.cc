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
char *h0835d918(char *p) __asm__("FUN_084ec31c");
int k0835d918(char *p) __asm__("FUN_0809e6ec");
char *b0835d918(char *p) __asm__("FUN_084ec2cc");
int m0835d918(char *p) __asm__("FUN_08c666fc");
int n0835d918(char *p) __asm__("FUN_08c6d43a");

void f0835d918(S *self) __asm__("FUN_0835d918");
void f0835d918(S *self)
{
    int b = k0835d918(h0835d918(self->m_c) + 0x1a8);
    if (self->m_4->m_fc) {
        m0835d918(b0835d918(self->m_c));
        n0835d918(b0835d918(self->m_c));
        self->m_4->m_964 = b;
    } else if (b == 0) {
        m0835d918(b0835d918(self->m_c));
        n0835d918(b0835d918(self->m_c));
        self->m_4->m_964 = b;
    }
}
