/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBProxyC2EiiiPiii=0x080936c8 _ZN9D081ce800C1Eii=0x081ce800 _ZTV9D081ce800=0x0940e934 _ZN9T08e3b8acC1Ei=0x08e3b8ac _ZN9T081da55cC1Ev=0x081da55c _ZN9T08e3bfb4C1Ev=0x08e3bfb4 _ZN9T08defd08C1Ev=0x08defd08 _ZN9T08e3274cC1Ei=0x08e3274c _ZN9D081da7b4C1Eii=0x081da7b4 _ZTV9D081da7b4=0x0940f554 _ZN9T08defe44C1Ei=0x08defe44 _ZN9D08f5fbd8C1Eii=0x08f5fbd8 _ZTV9D08f5fbd8=0x099305ac _ZN9T0832cfb4C1Ev=0x0832cfb4 _ZN9T08323508C1Ei=0x08323508 _ZN9T08322004C1Ev=0x08322004 _ZN9T08099b5cC1Ev=0x08099b5c _ZN9D09030758C1Eii=0x09030758 _ZTV9D09030758=0x0997d018 _ZTV9V09030758=0x09a31388 _ZN9T08084d46C1Ev=0x08084d46 _ZN9T0807dd08C1Ev=0x0807dd08 */

class CHBProxy {
public:
    CHBProxy(int a, int b, int kind, int *i, int x, int y);
    virtual ~CHBProxy();
    char m_[96];
};

struct T08e3b8ac { T08e3b8ac(int n); int m_0; };
struct T081da55c { T081da55c(); int m_0; };
struct T08e3bfb4 { T08e3bfb4(); int m_0; };
struct T08defd08 { T08defd08(); int m_0; };
struct T08e3274c { T08e3274c(int n); int m_0; };
struct T08defe44 { T08defe44(int n); int m_0; };
struct T0832cfb4 { T0832cfb4(); int m_0; };
struct T08323508 { T08323508(int n); int m_0; };
struct T08322004 { T08322004(); int m_0; };
struct T08099b5c { T08099b5c(); int m_0; };
struct T08084d46 { T08084d46(); short m_0; };
struct T0807dd08 { T0807dd08(); int m_0; };

struct V09030758 {
    V09030758() {}
    virtual ~V09030758();
};

int *info081ce800() __asm__("FUN_081ce7a4");
class D081ce800 : public CHBProxy {
public:
    D081ce800(int a, int b);
    virtual void f();
    T08e3b8ac m_100;
    char m_104[48];
    T081da55c m_152;
    char m_156[56];
    T08e3bfb4 m_212;
    char m_216[8];
    T08defd08 m_224;
    char m_228[8];
    T08e3274c m_236;
};

D081ce800::D081ce800(int a, int b) : CHBProxy(a, b, 16, info081ce800(), (int)this + 164, (int)this + 176), m_100(16), m_236(16)
{
}

int *info081da7b4() __asm__("FUN_081da75c");
class D081da7b4 : public CHBProxy {
public:
    D081da7b4(int a, int b);
    virtual void f();
    T08defe44 m_100;
    char m_104[56];
    T08defd08 m_160;
    char m_164[8];
    T08defe44 m_172;
};

D081da7b4::D081da7b4(int a, int b) : CHBProxy(a, b, 4, info081da7b4(), (int)this + 136, (int)this + 140), m_100(256), m_172(256)
{
}

int *info08f5fbd8() __asm__("FUN_08f5fa58");
class D08f5fbd8 : public CHBProxy {
public:
    D08f5fbd8(int a, int b);
    virtual void f();
    T0832cfb4 m_100;
    char m_104[28];
    T08323508 m_132;
    char m_136[8];
    T08322004 m_144;
    char m_148[84];
    T08099b5c m_232;
};

D08f5fbd8::D08f5fbd8(int a, int b) : CHBProxy(a, b, 25, info08f5fbd8(), (int)this + 108, (int)this + 112), m_132(0)
{
}

int *info09030758() __asm__("FUN_090306fc");
class D09030758 : public CHBProxy {
public:
    D09030758(int a, int b);
    virtual void f();
    char m_100[60];
    V09030758 m_160;
    short m_164;
    T08084d46 m_166;
    char m_168[4];
    T0807dd08 m_172;
};

D09030758::D09030758(int a, int b) : CHBProxy(a, b, 23, info09030758(), (int)this + 112, (int)this + 124)
{
}
