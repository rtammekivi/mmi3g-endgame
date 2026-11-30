/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN4CDsiD1Ev,_ZN4CDsiD0Ev */
/* asmtree-syms: _ZdlPv=0x08045420 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV4CDsi, 0x082c102c - 8");

struct CBase {
    void *owner;
    virtual ~CBase() {}
    virtual void o2() {}
    virtual void o3() {}
};

struct CDsi_Agl {
    unsigned dsta;
    unsigned sz;
};

struct CDsi : CBase {
    char pad8[4];
    unsigned pck_scr;
    unsigned pck_lbn;
    unsigned vobu_ea;
    unsigned ref1_ea;
    unsigned ref2_ea;
    char pad32[8];
    unsigned short cat;
    char pad42[6];
    unsigned ilvu_ea;
    char pad52[4];
    unsigned ilvu_sa;
    unsigned nxt_ilvu_sa;
    char pad64[0xb8 - 64];
    CDsi_Agl agl[9];
    char pad100[8];
    unsigned sri[42];
    char pad1b0[16];
    unsigned synca[32];

    unsigned scr() __asm__("FUN_0826da80");
    unsigned lbn() __asm__("FUN_0826daa0");
    unsigned end() __asm__("FUN_0826dac0");
    unsigned last_ref() __asm__("FUN_0826dae0");
    unsigned ilvu_end() __asm__("FUN_0826db00");
    unsigned ilvu_start() __asm__("FUN_0826db20");
    unsigned next_ilvu() __asm__("FUN_0826db40");
    unsigned angle_dest(int a) __asm__("FUN_0826db60");
    int search(int i) __asm__("FUN_0826db80");
    int seek(int dir, unsigned secs) __asm__("FUN_0826dbe0");
    unsigned sync_flag(int i) __asm__("FUN_0826dc60");
    unsigned sync_ofs(int i) __asm__("FUN_0826dc80");
    int ilvu_unit() __asm__("FUN_0826dca0");
    int has_ilvu() __asm__("FUN_0826dce0");
    int angle_ok(int a) __asm__("FUN_0826dd00");
};

unsigned CDsi::scr()
{
    return pck_scr;
}

unsigned CDsi::lbn()
{
    return pck_lbn;
}

unsigned CDsi::end()
{
    return vobu_ea;
}

unsigned CDsi::last_ref()
{
    if (ref2_ea)
        return ref2_ea;
    if (ref1_ea)
        return ref1_ea;
    return vobu_ea;
}

unsigned CDsi::ilvu_end()
{
    return pck_scr + ilvu_ea;
}

unsigned CDsi::ilvu_start()
{
    return ilvu_sa;
}

unsigned CDsi::next_ilvu()
{
    return nxt_ilvu_sa;
}

unsigned CDsi::angle_dest(int a)
{
    return pck_scr + (agl[a].dsta & 0x7fffffff);
}

int CDsi::search(int i)
{
    unsigned v = sri[i] & 0x3fffffff;
    int r = 0;
    if (v != 0x3fffffff) {
        if (i > 20) {
            r = -v;
            if (!v)
                r = -(sri[21] & 0x3fffffff);
        } else {
            r = v;
            if (!v)
                r = sri[20] & 0x3fffffff;
        }
    }
    return r;
}

int CDsi::seek(int dir, unsigned secs)
{
    int i;
    if (dir >= 0) {
        if (secs > 239)
            i = 1;
        else if (secs > 119)
            i = 2;
        else if (secs > 59)
            i = 3;
        else if (secs > 15)
            i = 4;
        else
            i = 20 - secs;
    } else {
        if (secs > 239)
            i = 40;
        else if (secs > 119)
            i = 39;
        else if (secs > 59)
            i = 38;
        else if (secs > 15)
            i = 37;
        else
            i = secs + 21;
    }
    return search(i);
}

unsigned CDsi::sync_flag(int i)
{
    return synca[i] >> 31 & 1;
}

unsigned CDsi::sync_ofs(int i)
{
    return synca[i] & 0x7fffffff;
}

int CDsi::ilvu_unit()
{
    int r = 0;
    if (cat >> 14 & 1 && cat >> 12 & 1)
        r = 1;
    return r;
}

int CDsi::has_ilvu()
{
    return ilvu_ea != 0 && ilvu_ea != 0xffffffff;
}

int CDsi::angle_ok(int a)
{
    return (agl[a].dsta & 0x7fffffff) != 0x7fffffff;
}

inline void *operator new(unsigned, void *p) { return p; }

template <int N> void dsi_mk(void *p) { new (p) CDsi; }
template void dsi_mk<0>(void *);
