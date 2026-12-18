/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct S19bc { int a, b, c; };
S19bc *f080a5dea(S19bc *self, const S19bc *o) __asm__("FUN_080a5dea");
S19bc *f080a5dea(S19bc *self, const S19bc *o)
{
    if (self != o) {
        int a = o->a;
        int b = o->b;
        self->a = a;
        int c = o->c;
        self->b = b;
        self->c = c;
    }
    return self;
}

S19bc *f080a6592(S19bc *self, const S19bc *o) __asm__("FUN_080a6592");
S19bc *f080a6592(S19bc *self, const S19bc *o)
{
    if (self != o) {
        int a = o->a;
        int b = o->b;
        self->a = a;
        int c = o->c;
        self->b = b;
        self->c = c;
    }
    return self;
}

S19bc *f080ae3bc(S19bc *self, const S19bc *o) __asm__("FUN_080ae3bc");
S19bc *f080ae3bc(S19bc *self, const S19bc *o)
{
    if (self != o) {
        int a = o->a;
        int b = o->b;
        self->a = a;
        int c = o->c;
        self->b = b;
        self->c = c;
    }
    return self;
}

S19bc *f09034998(S19bc *self, const S19bc *o) __asm__("FUN_09034998");
S19bc *f09034998(S19bc *self, const S19bc *o)
{
    if (self != o) {
        int a = o->a;
        int b = o->b;
        self->a = a;
        int c = o->c;
        self->b = b;
        self->c = c;
    }
    return self;
}
