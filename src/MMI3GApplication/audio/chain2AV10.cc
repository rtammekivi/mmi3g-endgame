/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Ref;
int use2(Ref *r) __asm__("FUN_08c6d43a");
Ref *ref2a4(int v) __asm__("FUN_084ec2a4");
Ref *ref290(int v) __asm__("FUN_084ec290");
int setx(Ref *r, int v) __asm__("FUN_0835df98");
int sety(Ref *r, int v) __asm__("FUN_0835d868");

struct O0835e2a0 {
    char m_0[16];
    int m_f;
};
void f0835e2a0(O0835e2a0 *self, int *p) __asm__("FUN_0835e2a0");
void f0835e2a0(O0835e2a0 *self, int *p)
{
    setx(ref2a4(self->m_f), *p ^ 1);
    use2(ref2a4(self->m_f));
}

struct S0835f2fc {
    char m_0[0x9f4];
    int m_9f4;
};
struct O0835f2fc {
    char m_0[4];
    S0835f2fc *m_s;
    char m_8[4];
    int m_f;
};
void f0835f2fc(O0835f2fc *self) __asm__("FUN_0835f2fc");
void f0835f2fc(O0835f2fc *self)
{
    int v = self->m_s->m_9f4 ^ 1;
    setx(ref2a4(self->m_f), v);
    use2(ref2a4(self->m_f));
}

struct S0835f3c4 {
    char m_0[8];
    int m_8;
};
struct O0835f3c4 {
    char m_0[4];
    char *m_s;
    char m_8[4];
    int m_f;
};
void f0835f3c4(O0835f3c4 *self) __asm__("FUN_0835f3c4");
void f0835f3c4(O0835f3c4 *self)
{
    S0835f3c4 *s = (S0835f3c4 *)(self->m_s + 0x9f0);
    sety(ref290(self->m_f), s->m_8);
    use2(ref290(self->m_f));
}
