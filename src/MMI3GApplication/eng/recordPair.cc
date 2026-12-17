/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc */

extern "C" void *memset(void *, int, unsigned);

struct A08921950 {
    int x, y;
};

struct B08921950 {
    int v[3];
};

struct S08921950 {
    A08921950 a;
    B08921950 b;
};

void f08921950(S08921950 *self, const A08921950 &a, const B08921950 &b) __asm__("FUN_08921950");
void f08921950(S08921950 *self, const A08921950 &a, const B08921950 &b)
{
    self->a = a;
    self->b = b;
}

void f08921bc8(S08921950 *self) __asm__("FUN_08921bc8");
void f08921bc8(S08921950 *self)
{
    A08921950 z = { 0, 0 };
    self->a = z;
    memset(&self->b, 0, sizeof self->b);
}

S08921950 *f08921bec(S08921950 *self, const S08921950 &o) __asm__("FUN_08921bec");
S08921950 *f08921bec(S08921950 *self, const S08921950 &o)
{
    if (self != &o) {
        self->a = o.a;
        self->b = o.b;
    }
    return self;
}
