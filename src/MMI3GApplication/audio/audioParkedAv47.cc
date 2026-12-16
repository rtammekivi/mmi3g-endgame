/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1GC1EPvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */

struct G { int a, b; G(void *, ...); ~G(); };

struct Sub086d7e7c { int op(const void *) __asm__("FUN_08609dd0"); };
struct C086d7e7c {
    char pad[44];
    Sub086d7e7c m_sub;
    char pad2[31];
    void *m_76;
    void f(const void *p) __asm__("FUN_086d7e7c");
};
void C086d7e7c::f(const void *p) { G g(m_76); m_sub.op(p); }

struct C086d8150 {
    char pad[76];
    void *m_76;
    void op(const void *) __asm__("FUN_086d7b6c");
    void f(const void *p) __asm__("FUN_086d8150");
};
void C086d8150::f(const void *p) { G g(m_76); op(p); }

struct Pair { int a, b; };

struct Data0845c060 { char pad[36]; Pair p; inline void set(const Pair &v) { p = v; } };
struct Msg0845c060 { char pad[56]; Data0845c060 d; };
struct C0845c060 {
    Msg0845c060 *alloc(int) __asm__("FUN_0845be3c");
    void send(Msg0845c060 *) __asm__("FUN_08093164");
    void f(const Pair &v) __asm__("FUN_0845c060");
};
void C0845c060::f(const Pair &v) { Msg0845c060 *m = alloc(4); m->d.set(v); send(m); }

struct Data0845c200 { char pad[12]; Pair p; inline void set(const Pair &v) { p = v; } };
struct Msg0845c200 { char pad[120]; Data0845c200 d; };
struct C0845c200 {
    Msg0845c200 *alloc(int) __asm__("FUN_0845be3c");
    void send(Msg0845c200 *) __asm__("FUN_08093164");
    void f(const Pair &v) __asm__("FUN_0845c200");
};
void C0845c200::f(const Pair &v) { Msg0845c200 *m = alloc(13); m->d.set(v); send(m); }

struct Data08465c0c { char pad[8]; Pair p; inline void set(const Pair &v) { p = v; } };
struct Msg08465c0c { char pad[56]; Data08465c0c d; };
struct C08465c0c {
    Msg08465c0c *alloc(int) __asm__("FUN_08465b80");
    void send(Msg08465c0c *) __asm__("FUN_08093164");
    void f(const Pair &v) __asm__("FUN_08465c0c");
};
void C08465c0c::f(const Pair &v) { Msg08465c0c *m = alloc(1); m->d.set(v); send(m); }

struct Data08465dec { char pad[64]; Pair p; inline void set(const Pair &v) { p = v; } };
struct Msg08465dec { char pad[56]; Data08465dec d; };
struct C08465dec {
    Msg08465dec *alloc(int) __asm__("FUN_08465b80");
    void send(Msg08465dec *) __asm__("FUN_08093164");
    void f(const Pair &v) __asm__("FUN_08465dec");
};
void C08465dec::f(const Pair &v) { Msg08465dec *m = alloc(8); m->d.set(v); send(m); }

struct Sub08699590 { int check() __asm__("FUN_0875e710"); };
struct In08699590 { char pad[0x9e0]; Sub08699590 s; };
struct C08699590 { char pad[92]; In08699590 *p; int f() __asm__("FUN_08699590"); };
int C08699590::f() { int r; if (p->s.check() != 0) r = 1; else r = 0; return r; }

struct Sub0869a124 { int check() __asm__("FUN_08760fb8"); };
struct In0869a124 { char pad[0x2158]; Sub0869a124 s; };
struct C0869a124 { char pad[92]; In0869a124 *p; int f() __asm__("FUN_0869a124"); };
int C0869a124::f() { int r; if (p->s.check() != 0) r = 1; else r = 0; return r; }

struct Sub0869a274 { int check(int) __asm__("FUN_0875e0a0"); };
struct In0869a274 { char pad[0x6a0]; Sub0869a274 s; };
struct C0869a274 { char pad[92]; In0869a274 *p; int f(const int &v) __asm__("FUN_0869a274"); };
int C0869a274::f(const int &v) { int r; if (p->s.check(v) != 0) r = 1; else r = 0; return r; }

struct Sub086cf1f4 { int check() __asm__("FUN_08c6d43a"); };
struct In086cf1f4 { char pad[0x17f8]; Sub086cf1f4 s; };
struct C086cf1f4 { char pad[92]; In086cf1f4 *p; int f() __asm__("FUN_086cf1f4"); };
int C086cf1f4::f() { int r; if (p->s.check() != 0) r = 1; else r = 0; return r; }

struct InFlag { int m_0; int m_flag; };
struct CFlag {
    char pad[0x13c];
    InFlag m_in;
    unsigned char m_144;
    unsigned char m_145;
    unsigned char m_146;
    unsigned char m_147;
    unsigned char m_148;
    unsigned char m_149;
    void notify() __asm__("FUN_085fdbbc");
    void set145(unsigned char v) __asm__("FUN_085fe548");
    void set146(unsigned char v) __asm__("FUN_085fe590");
    void set149(unsigned char v) __asm__("FUN_085fdd50");
};
void CFlag::set145(unsigned char v) { if (m_145 != v) { if (m_in.m_flag) notify(); m_145 = v; m_in.m_flag = 1; } }
void CFlag::set146(unsigned char v) { if (m_146 != v) { if (m_in.m_flag) notify(); m_146 = v; m_in.m_flag = 1; } }
void CFlag::set149(unsigned char v) { if (m_149 != v) { if (m_in.m_flag) notify(); m_149 = v; m_in.m_flag = 1; } }

struct Data0845bf28 {
    char pad[16];
    int x;
    Pair p;
    inline void setP(const Pair &v) { p = v; }
    inline void setX(const int &v) { x = v; }
};
struct Msg0845bf28 { char pad[56]; Data0845bf28 d; };
struct C0845bf28 {
    Msg0845bf28 *alloc(int) __asm__("FUN_0845be3c");
    void send(Msg0845bf28 *) __asm__("FUN_08093164");
    void f(const Pair &p, const int &x) __asm__("FUN_0845bf28");
};
void C0845bf28::f(const Pair &p, const int &x) {
    Msg0845bf28 *m = alloc(10);
    m->d.setP(p);
    m->d.setX(x);
    send(m);
}
