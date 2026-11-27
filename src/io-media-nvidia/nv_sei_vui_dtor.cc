/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
struct CSeiVuiI {
    virtual void key();
    virtual ~CSeiVuiI() {}
};

struct CImplSeiVui : CSeiVuiI {
    virtual void key2();
    virtual ~CImplSeiVui();
    int f4;
    int bs;
    unsigned char *buf;
    char pad[76 - 16];
    unsigned char *buf2;
};

CImplSeiVui::~CImplSeiVui()
{
    if (buf2) {
        delete buf2;
        buf2 = 0;
    }
    if (buf) {
        delete buf;
        buf = 0;
    }
}

__asm__(".set _ZTV11CImplSeiVui, d_082bfa50\n\t.set _ZTV8CSeiVuiI, d_082bface + 2");
extern "C" void FUN_08256a00(void) __attribute__((alias("_ZN11CImplSeiVuiD2Ev")));
extern "C" void FUN_08256a80(void) __attribute__((alias("_ZN11CImplSeiVuiD1Ev")));
extern "C" void FUN_08256b00(void) __attribute__((alias("_ZN11CImplSeiVuiD0Ev")));
