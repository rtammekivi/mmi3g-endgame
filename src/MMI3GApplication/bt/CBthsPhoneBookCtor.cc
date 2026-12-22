/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 memset=0x0804b7cc _ZN6C9a281C2EPKc=0x091417e8 _ZN6C9a282C2EPKc=0x091b5100 _ZN6C9a283C2EPKc=0x09122888 _ZN6C9a284C2EPKc=0x0919e090 _ZN6C9a285C2EPKc=0x091cc6fc _ZN6C9a286C2EPKc=0x091d0dd0 _ZN6C9a287C2Ev=0x08075388 _ZN7CM9a28AC1Ev=0x08836880 _ZN7CM9a28BC1Ev=0x08839364 _ZN7CM9a28CC1Ev=0x085bf2b0 _ZN7CM9a28DC1Ev=0x080642b0 _ZN7CM9a28EC1Ev=0x08839a08 _ZN7CCrc9a2C1Ei=0x08c7cd80 _ZN9C08839a28C1EPv=0x08839a28 _ZTV9C08839a28=0x09662d30 */
#include "CHBTrace.h"
#include "CHBString.h"

extern "C" void *memset(void *, int, unsigned int);
extern const CHBTraceInfo trace_9a28 __asm__("d_09cfd724");
extern const char s_9a28_1[] __asm__("s_0966408c");
extern const char s_9a28_2[] __asm__("s_096640a0");
extern const char s_9a28_3[] __asm__("s_096640b8");
extern const char s_9a28_4[] __asm__("s_09663b78");
extern const char s_9a28_5[] __asm__("s_096640d0");

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V8(p) V4(p##a) V4(p##b)
#define V16(p) V8(p##a) V8(p##b)
#define V32(p) V16(p##a) V16(p##b)

class C9a281A { public: V32(a) V32(b) V8(c) char m[12]; };
class C9a281B { public: V4(a) char m[8]; };
class C9a281 : public C9a281A, public C9a281B { public: virtual void aaaa0(); C9a281(const char *); };

class C9a282A { public: V8(a) virtual void b0(); virtual void b1(); char m[12]; };
class C9a282B { public: V4(a) char m[8]; };
class C9a282 : public C9a282A, public C9a282B { public: virtual void aa0(); C9a282(const char *); };

class C9a283A { public: V32(a) V16(b) V8(c) V4(d) virtual void e0(); virtual void e1(); virtual void e2(); char m[12]; };
class C9a283B { public: V4(a) char m[8]; };
class C9a283 : public C9a283A, public C9a283B { public: virtual void aaaa0(); C9a283(const char *); };

class C9a284A { public: V32(a) V8(b) char m[12]; };
class C9a284B { public: V4(a) char m[8]; };
class C9a284 : public C9a284A, public C9a284B { public: virtual void aaaa0(); C9a284(const char *); };

class C9a285A { public: V16(a) virtual void b0(); char m[12]; };
class C9a285B { public: V4(a) char m[8]; };
class C9a285 : public C9a285A, public C9a285B { public: virtual void aaa0(); C9a285(const char *); };

class C9a286A { public: V8(a) char m[12]; };
class C9a286B { public: V4(a) char m[8]; };
class C9a286 : public C9a286A, public C9a286B { public: virtual void aa0(); C9a286(const char *); };

class C9a287 { public: virtual void z0(); C9a287(); char m[0x64]; };

struct CM9a28A { char m[20]; CM9a28A(); };
struct CM9a28B { char m[20]; CM9a28B(); };
struct CM9a28C { char m[0x158]; CM9a28C(); };
struct CM9a28D { char m[16]; CM9a28D(); };
struct CM9a28E { char m[20]; CM9a28E(); };
struct CCrc9a2 { int m[3]; CCrc9a2(int x); };

class C08839a28 : public C9a281, public C9a282, public C9a283, public C9a284, public C9a285, public C9a286, public C9a287 {
public:
    virtual void aaaa0();
    C08839a28(void *arg);
    char m_110[36];
    CM9a28A m_134;
    int m_148;
    char m_14c[28];
    CM9a28B m_168;
    CM9a28C m_17c;
    CM9a28D m_2d4;
    CHBString m_2e4;
    CM9a28E m_2e8;
    int m_2fc;
    void *m_300;
    int m_304;
    CCrc9a2 *m_308;
};

C08839a28::C08839a28(void *arg)
    : C9a281(s_9a28_1), C9a282(s_9a28_1), C9a283(s_9a28_2),
      C9a284(s_9a28_3), C9a285(s_9a28_3), C9a286(s_9a28_3), C9a287(),
      m_134(), m_148(0), m_168(), m_17c(), m_2d4(), m_2e4(s_9a28_4),
      m_2e8(), m_300(arg), m_304(0)
{
    CHBTrace trace(&trace_9a28);
    trace.info(s_9a28_5);
    m_308 = new CCrc9a2(1);
    memset(m_110, 0, 36);
}
