/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct MutexGuardL {
    void *m;
    MutexGuardL(void *p) : m(p) { lock(p); }
    ~MutexGuardL() { unlock(m); }
    static void lock(void *) __asm__("FUN_0806b8b0");
    static void unlock(void *) __asm__("FUN_0806b908");
};
struct X08082b24 {
    virtual void v0(); virtual void v1(); virtual void v2(); 
    virtual int get();
};
extern char mtx08082b24[] __asm__("d_09a6b5bc");
X08082b24 *find08082b24(void *a) __asm__("FUN_08082970");
int f08082b24(void *a) __asm__("FUN_08082b24");
int f08082b24(void *a)
{
    MutexGuardL g(mtx08082b24);
    int r = 0;
    X08082b24 *x = find08082b24(a);
    if (x)
        r = x->get();
    return r;
}

struct X08082b7c {
    virtual void v0(); virtual void v1(); 
    virtual int get();
};
extern char mtx08082b7c[] __asm__("d_09a6b5bc");
X08082b7c *find08082b7c(void *a) __asm__("FUN_08082970");
int f08082b7c(void *a) __asm__("FUN_08082b7c");
int f08082b7c(void *a)
{
    MutexGuardL g(mtx08082b7c);
    int r = 0;
    X08082b7c *x = find08082b7c(a);
    if (x)
        r = x->get();
    return r;
}
