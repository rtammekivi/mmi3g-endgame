/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */

void forward08(char *p) __asm__("FUN_0807dd08");
void fwd089ba6b0(char *self) __asm__("FUN_089ba6b0");

void fwd089ba6b0(char *self)
{
    forward08(self + 8);
}

void dec089ba99c(int *p) __asm__("FUN_089ba99c");

void dec089ba99c(int *p)
{
    int v = *p;
    *p = v > 0 ? v - 1 : 0;
}

void callMore089bc528(int *a, int b, int c, int d) __asm__("FUN_089bc528");
void fwd089bc628(int *a, int d) __asm__("FUN_089bc628");

void fwd089bc628(int *a, int d)
{
    callMore089bc528(a, *a, 1, d);
}

struct Sink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void a18(int *);
    virtual void a19(int *);
    virtual void a20(int *);
    virtual void a21(int *);
};

struct Holder {
    char m_0[136];
};

void call089ba7d8(Holder *self) __asm__("FUN_089ba7d8");
void call089ba810(Holder *self) __asm__("FUN_089ba810");
void call089ba848(Holder *self) __asm__("FUN_089ba848");
void call089ba880(Holder *self) __asm__("FUN_089ba880");

void call089ba7d8(Holder *self)
{
    int zero;
    ((Sink *)((char *)self + 136))->a18(&(zero = 0));
}

void call089ba810(Holder *self)
{
    int zero;
    ((Sink *)((char *)self + 136))->a19(&(zero = 0));
}

void call089ba848(Holder *self)
{
    int zero;
    ((Sink *)((char *)self + 136))->a20(&(zero = 0));
}

void call089ba880(Holder *self)
{
    int zero;
    ((Sink *)((char *)self + 136))->a21(&(zero = 0));
}

struct Arr {
    int m_0;
    int m_4;
    int *m_8;
};

int get089b764a(Arr *self, int i) __asm__("FUN_089b764a");

int get089b764a(Arr *self, const int i)
{
    if (i >= 0 && i < self->m_4)
        return self->m_8[i];
    return -2;
}

struct Rec {
    char m_0[24];
    short m_24;
};

Rec *base089b9804(Rec *self, const Rec *o) __asm__("FUN_0836bf20");
Rec *copy089b9804(Rec *self, const Rec *o) __asm__("FUN_089b9804");

Rec *copy089b9804(Rec *self, const Rec *o)
{
    base089b9804(self, o);
    self->m_24 = o->m_24;
    return self;
}
