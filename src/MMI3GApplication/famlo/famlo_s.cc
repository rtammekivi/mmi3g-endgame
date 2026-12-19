/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L080d8fb8 {
    int count;
};
void *at080d8fb8(L080d8fb8 *l, int i) __asm__("FUN_0806baf8");
struct X080d8fb8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int test(void *e);
};
int f080d8fb8(X080d8fb8 *self, L080d8fb8 *l) __asm__("FUN_080d8fb8");
int f080d8fb8(X080d8fb8 *self, L080d8fb8 *l)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d8fb8(l, i);
        if (self->test(e))
            r = 1;
    }
    return r;
}

struct L080d9068 {
    int count;
};
void *at080d9068(L080d9068 *l, int i) __asm__("FUN_0806baf8");
struct X080d9068 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int test(void *e);
};
int f080d9068(X080d9068 *self, L080d9068 *l) __asm__("FUN_080d9068");
int f080d9068(X080d9068 *self, L080d9068 *l)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d9068(l, i);
        if (self->test(e))
            r = 1;
    }
    return r;
}

struct L080d9118 {
    int count;
};
void *at080d9118(L080d9118 *l, int i) __asm__("FUN_0806baf8");
struct X080d9118 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int test(void *e);
};
int f080d9118(X080d9118 *self, L080d9118 *l) __asm__("FUN_080d9118");
int f080d9118(X080d9118 *self, L080d9118 *l)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d9118(l, i);
        if (self->test(e))
            r = 1;
    }
    return r;
}

struct L080fa410 {
    int count;
};
void *at080fa410(L080fa410 *l, int i) __asm__("FUN_0806baf8");
struct X080fa410 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int test(void *e);
};
int f080fa410(X080fa410 *self, L080fa410 *l) __asm__("FUN_080fa410");
int f080fa410(X080fa410 *self, L080fa410 *l)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080fa410(l, i);
        if (self->test(e))
            r = 1;
    }
    return r;
}

struct L08559a6c {
    int count;
};
void *at08559a6c(L08559a6c *l, int i) __asm__("FUN_0806baf8");
struct X08559a6c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); 
    virtual int test(void *e);
};
int f08559a6c(X08559a6c *self, L08559a6c *l) __asm__("FUN_08559a6c");
int f08559a6c(X08559a6c *self, L08559a6c *l)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at08559a6c(l, i);
        if (self->test(e))
            r = 1;
    }
    return r;
}
