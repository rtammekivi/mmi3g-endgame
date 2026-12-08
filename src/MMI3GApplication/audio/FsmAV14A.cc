/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Sub { char pad[36]; int m_36; int m_40; };
struct Obj { char pad[64]; Sub sub; };
struct S { char pad[28]; char *m_p; Obj &obj() { return *(Obj *)(m_p + 0x89c); } };
void g(Obj *p, const int &z) __asm__("FUN_083514cc");
void f08363a78(char *self) __asm__("FUN_08363a78");
void f08363a78(char *self)
{
    S *s = (S *)(self + 124);
    s->obj().sub.m_40 = 0;
    g(&s->obj(), 0);
}
void f08363a3c(char *self, const int *v) __asm__("FUN_08363a3c");
void f08363a3c(char *self, const int *v)
{
    S *s = (S *)(self + 124);
    s->obj().sub.m_40 = 1;
    s->obj().sub.m_36 = *v;
    g(&s->obj(), 1);
}
