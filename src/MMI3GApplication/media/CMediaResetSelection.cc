/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t08776110 __asm__("d_09cf7f54");
extern const char m08776110[] __asm__("s_095e94bc");

struct Info08776110 {
    char m_0[44];
    int m_type;
};

struct Source08776110 {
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual Info08776110 *info(const unsigned long long &r);
};

struct Sel08776110 {
    char m_0[8];
    unsigned short m_8;
    void resetA() __asm__("FUN_087a4b3c");
    void resetB() __asm__("FUN_087a4bac");
    void finish() __asm__("FUN_087a4cc0");
};

struct Flag08776110 {
    void set(int id) __asm__("FUN_087a65e0");
};

struct Opt08776110 {
    void set(const int &v) __asm__("FUN_087a0d98");
};

struct Base08776110 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void notify(int v);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void changed(const long long *v);
    void unreg(unsigned id) __asm__("FUN_0918f940");

    char m_4[0xc8 - 4];
    int m_c8;
    char m_cc[0xf4 - 0xcc];
    int m_f4;
};

struct Primary08776110 {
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
    virtual void refresh();

    char m_4[16];
};

class CMediaResetSelection : public Primary08776110, public Base08776110 {
public:
    void resetSelection() __asm__("FUN_08776110");
    void f08774d3c() __asm__("FUN_08774d3c");
    void f087760cc() __asm__("FUN_087760cc");
    void f087760e8() __asm__("FUN_087760e8");

    char *at(int off) { return (char *)this + off; }
};

void CMediaResetSelection::resetSelection()
{
    CHBTrace trace(&t08776110);
    Sel08776110 *sel = (Sel08776110 *)at(0x1adc);
    trace.info(m08776110);
    if ((sel->m_8 >> 2) & 1) {
        refresh();
    } else {
        unsigned long long r = (unsigned)m_c8;
        if (((Source08776110 *)at(0x1e8))->info(r)->m_type != 8)
            sel->resetA();
        else
            sel->resetB();
        ((Flag08776110 *)at(0x33c))->set(1);
        ((Flag08776110 *)at(0x33c))->set(0);
        char *c = at(0x1a7c);
        *(long long *)(c + 8) = 0;
        unreg(0xc0000002);
        notify(m_f4);
        *(int *)(c + 4) = 0;
        *(long long *)(at(0x1a3c) + 40) = 0;
        changed((long long *)at(0x1a64));
        int z = 0;
        ((Opt08776110 *)at(0x190c))->set(z);
        ((Sel08776110 *)at(0x1adc))->finish();
        f08774d3c();
        f087760cc();
        f087760e8();
    }
}
