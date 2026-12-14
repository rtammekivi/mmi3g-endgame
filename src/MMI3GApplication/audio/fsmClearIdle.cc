/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

struct Sub08362c50 {
    char m_pad[0x94];
    int m_94;
    int m_98;
    int m_9c[2];
    int m_a4;
    void set(int v) { m_a4 = v; }
    int a() const { return m_94; }
    int b() const { return m_98; }
};

struct Owner08362c50 {
    char m_pad0[0x84];
    Sub08362c50 m_84;
    char m_pad1[0x7f4 - 0x84 - sizeof(Sub08362c50)];
    Sub08362c50 m_7f4;
};

struct Self08362c50 {
    int m_0, m_4;
    Owner08362c50 *m_8;
    int m_c;
    char *m_10;
};

char *x084ec3bc(char *a) __asm__("FUN_084ec3bc");
int z08c5d65c(char *a) __asm__("FUN_08c5d65c");
void f08362c50(Self08362c50 *self) __asm__("FUN_08362c50");

void f08362c50(Self08362c50 *self)
{
    self->m_8->m_7f4.set(0);
    if (self->m_8->m_84.a() == 0 && self->m_8->m_84.b() == 0) {
        z08c5d65c(x084ec3bc(self->m_10));
    }
}
