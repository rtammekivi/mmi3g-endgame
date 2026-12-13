/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c */
extern "C" char d_09cf7e7c[], s_095e90a8[];
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void info(const char *fmt, ...) asm("FUN_08079ddc");
};
struct Tmp {
    int m_p[4];
    int m_a;
    int m_b;
};
struct Pos {
    int m_p[4];
    int m_a;
    int m_b;
};
void tmpCtor(Tmp *t) asm("FUN_0918ecf4");
void tmpDtor(Tmp *t) asm("FUN_0918ed40");
struct Runner {
    void start() asm("FUN_087a4c9c");
    int m_0[8];
    int m_32;
};
struct Sink {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void send(Tmp *t);
};
struct Owner {
    void f(const int &a, const int &b) asm("FUN_087757a8");
    char m_0[20];
    Sink m_20;
    char m_24[0x1ac4 - 24];
    Pos m_pos;
    Runner m_runner;
    Sink *sink() { return &m_20; }
};
void Owner::f(const int &a, const int &b)
{
    Log log(d_09cf7e7c);
    log.info(s_095e90a8, a, b);
    Runner *r = &m_runner;
    if (r->m_32) {
        Tmp t;
        Tmp *tp = &t;
        __asm__("" : "+r"(tp));
        tmpCtor(tp);
        register int p0 __asm__("r1") = m_pos.m_p[0];
        register int p1 __asm__("r2") = m_pos.m_p[1];
        t.m_p[0] = p0;
        register int p2 __asm__("r1") = m_pos.m_p[2];
        t.m_p[1] = p1;
        register int p3 __asm__("r2") = m_pos.m_p[3];
        t.m_p[2] = p2;
        t.m_p[3] = p3;
        t.m_a = a;
        t.m_b = b;
        sink()->send(tp);
        tmpDtor(tp);
    } else {
        m_pos.m_a = a;
        m_pos.m_b = b;
        r->start();
    }
}
