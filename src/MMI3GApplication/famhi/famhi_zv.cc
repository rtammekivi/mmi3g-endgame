/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9X092f2308D2Ev=0x092f2308 _ZN9B092f2308D2Ev=0x092f2fa4 _ZN9N092f2308D1Ev=0x092f3d9c _ZTV9X092f2308=0x09a0a364 _ZdlPv=0x0807e414 _ZN9X092f235cD2Ev=0x092f235c _ZN9B092f235cD2Ev=0x092f2fa4 _ZN9N092f235cD1Ev=0x092f3d9c _ZTV9X092f235c=0x09a0a364 _ZdlPv=0x0807e414 _ZN9X09320ab8D2Ev=0x09320ab8 _ZN9B09320ab8D2Ev=0x092f2fa4 _ZN9N09320ab8D1Ev=0x092f3bc8 _ZTV9X09320ab8=0x09a0e0e4 _ZdlPv=0x0807e414 _ZN9X09320b0cD2Ev=0x09320b0c _ZN9B09320b0cD2Ev=0x092f2fa4 _ZN9N09320b0cD1Ev=0x092f3bc8 _ZTV9X09320b0c=0x09a0e0e4 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct N092f2308 { int v; N092f2308 *next; ~N092f2308(); };
struct B092f2308 { virtual ~B092f2308(); };
struct X092f2308 : B092f2308 {
    char pad[4];
    N092f2308 *head;
    virtual void key();
    virtual ~X092f2308();
};
X092f2308::~X092f2308()
{
    for (N092f2308 *n = head; n; ) {
        N092f2308 *nx = n->next;
        delete n;
        n = nx;
    }
}

struct N092f235c { int v; N092f235c *next; ~N092f235c(); };
struct B092f235c { virtual ~B092f235c(); };
struct X092f235c : B092f235c {
    char pad[4];
    N092f235c *head;
    virtual void key();
    virtual ~X092f235c();
};
X092f235c::~X092f235c()
{
    for (N092f235c *n = head; n; ) {
        N092f235c *nx = n->next;
        delete n;
        n = nx;
    }
}

struct N09320ab8 { int v; N09320ab8 *next; ~N09320ab8(); };
struct B09320ab8 { virtual ~B09320ab8(); };
struct X09320ab8 : B09320ab8 {
    char pad[4];
    N09320ab8 *head;
    virtual void key();
    virtual ~X09320ab8();
};
X09320ab8::~X09320ab8()
{
    for (N09320ab8 *n = head; n; ) {
        N09320ab8 *nx = n->next;
        delete n;
        n = nx;
    }
}

struct N09320b0c { int v; N09320b0c *next; ~N09320b0c(); };
struct B09320b0c { virtual ~B09320b0c(); };
struct X09320b0c : B09320b0c {
    char pad[4];
    N09320b0c *head;
    virtual void key();
    virtual ~X09320b0c();
};
X09320b0c::~X09320b0c()
{
    for (N09320b0c *n = head; n; ) {
        N09320b0c *nx = n->next;
        delete n;
        n = nx;
    }
}
