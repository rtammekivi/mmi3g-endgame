/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN4CPciD1Ev,_ZN4CPciD0Ev */
/* asmtree-syms: _ZdlPv=0x08045420 */
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV4CHli, 0x082c1000 - 8");
__asm__(".set _ZTV4CPci, 0x082c0fd4 - 8");

struct CBase {
    void *owner;
    virtual ~CBase() {}
    virtual void o2() {}
    virtual void o3() {}
};

struct CHli : CBase {
    char d[0x2fc + 20 - 8];
    ~CHli() {}
    virtual void k();
};

struct CPci : CBase {
    char pad8[64];
    CHli hli;
};

inline void *operator new(unsigned, void *p) { return p; }

template <int N> void pci_mk(void *p) { new (p) CPci; }
template void pci_mk<0>(void *);
