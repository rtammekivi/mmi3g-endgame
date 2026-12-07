/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9Browser7GC1ERKS_=0x08f668c4 _ZN12Browser7BaseC2Ei=0x083a6ab4 _ZN12Browser7BaseC1Ei=0x083a6ab4 _ZN11Browser7MsgC1EiiiiRK9Browser7G=0x083a695c _ZTV11Browser7Msg=0x094eb1d4 */
#pragma interface

struct Browser7G {
    Browser7G(const Browser7G &o);
    int m_d;
};

class Browser7Base {
public:
    Browser7Base(int a);
    virtual ~Browser7Base();

private:
    int m_4;
    int m_8;
};

class Browser7Msg : public Browser7Base {
public:
    Browser7Msg(int a, int b, int c, int d, const Browser7G &e);

private:
    int m_12;
    int m_16;
    int m_20;
    Browser7G m_24;
};

Browser7Msg::Browser7Msg(int a, int b, int c, int d, const Browser7G &e)
    : Browser7Base(a), m_12(b), m_16(c), m_20(d), m_24(e)
{
}
