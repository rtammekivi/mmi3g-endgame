/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct L080d900c {
    int count;
};
void *at080d900c(L080d900c *l, int i) __asm__("FUN_0806baf8");
struct X080d900c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual int test(void *e, int c);
};
int f080d900c(X080d900c *self, L080d900c *l, int c) __asm__("FUN_080d900c");
int f080d900c(X080d900c *self, L080d900c *l, int c)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d900c(l, i);
        if (self->test(e, c))
            r = 1;
    }
    return r;
}

struct L080d90bc {
    int count;
};
void *at080d90bc(L080d90bc *l, int i) __asm__("FUN_0806baf8");
struct X080d90bc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual int test(void *e, int c);
};
int f080d90bc(X080d90bc *self, L080d90bc *l, int c) __asm__("FUN_080d90bc");
int f080d90bc(X080d90bc *self, L080d90bc *l, int c)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d90bc(l, i);
        if (self->test(e, c))
            r = 1;
    }
    return r;
}

struct L080d916c {
    int count;
};
void *at080d916c(L080d916c *l, int i) __asm__("FUN_0806baf8");
struct X080d916c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual int test(void *e, int c);
};
int f080d916c(X080d916c *self, L080d916c *l, int c) __asm__("FUN_080d916c");
int f080d916c(X080d916c *self, L080d916c *l, int c)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080d916c(l, i);
        if (self->test(e, c))
            r = 1;
    }
    return r;
}

struct L080fa464 {
    int count;
};
void *at080fa464(L080fa464 *l, int i) __asm__("FUN_0806baf8");
struct X080fa464 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual int test(void *e, int c);
};
int f080fa464(X080fa464 *self, L080fa464 *l, int c) __asm__("FUN_080fa464");
int f080fa464(X080fa464 *self, L080fa464 *l, int c)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at080fa464(l, i);
        if (self->test(e, c))
            r = 1;
    }
    return r;
}

struct L08559a00 {
    int count;
};
void *at08559a00(L08559a00 *l, int i) __asm__("FUN_0806baf8");
struct X08559a00 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); 
    virtual int test(void *e, int c);
};
int f08559a00(X08559a00 *self, L08559a00 *l, int c) __asm__("FUN_08559a00");
int f08559a00(X08559a00 *self, L08559a00 *l, int c)
{
    int i;
    int r = 0;
    for (i = 0; i < l->count; i++) {
        void *e = at08559a00(l, i);
        if (self->test(e, c))
            r = 1;
    }
    return r;
}
