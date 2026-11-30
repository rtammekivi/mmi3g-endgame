/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN5CVmgiD1Ev,_ZN5CVmgiD0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV5CVmgi, 0x082c0ed4 - 8");
__asm__(".set _ZN9CVmgi_MatC1EP8sr_title, FUN_08290700");
__asm__(".set _ZN8CTt_SrptC1EP8sr_title, FUN_08269620");
__asm__(".set _ZN13CVmgm_Pgci_UtC1EP8sr_title, FUN_08268980");
__asm__(".set _ZN9CPtl_MaitC1EP8sr_title, FUN_08269a00");
__asm__(".set _ZN9CVts_AtrtC1EP8sr_title, FUN_082901c0");
__asm__(".set _ZN9CTxtdt_MgC1EP8sr_title, FUN_082693a0");

struct sr_title {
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
    virtual int *get();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void *read(int a, unsigned off);
};

struct vt_disc {
    char d[4];
    unsigned short pgci_ut;
    char d6[32 - 6];
    unsigned short ptl_mait;
};
vt_disc *vt_disc_of(int *t) __asm__("FUN_08205ac0");

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVmgi_Mat : CBase {
    unsigned x8;
    unsigned x12;
    unsigned tt_srpt;
    unsigned pgci_ut;
    unsigned ptl_mait;
    unsigned vts_atrt;
    unsigned txtdt_mg;
    char d36[64 - 36];
    CVmgi_Mat(sr_title *o);
    void load(void *p) __asm__("FUN_08290720");
};

struct CTt_Srpt : CBase {
    char d[0x4f8 - 72 - 8];
    CTt_Srpt(sr_title *o);
    void load(void *p) __asm__("FUN_08269640");
};

struct CVmgm_Pgci_Ut : CBase {
    unsigned short id;
    char d[0x14 - 10];
    CVmgm_Pgci_Ut(sr_title *o);
    void load(void *p) __asm__("FUN_082689a0");
};

struct CPtl_Mait : CBase {
    char d[0x648 - 8];
    unsigned short id;
    char d2[6];
    CPtl_Mait(sr_title *o);
    void load(void *p) __asm__("FUN_08269a20");
};

struct CVts_Atrt : CBase {
    CVts_Atrt(sr_title *o);
    void load(void *p) __asm__("FUN_082901e0");
};

struct CTxtdt_Mg : CBase {
    char d[8];
    CTxtdt_Mg(sr_title *o);
    void load(void *p) __asm__("FUN_082693c0");
};

struct CVmgi : CBase {
    CVmgi_Mat mat;
    CTt_Srpt tt;
    CVmgm_Pgci_Ut pgci_ut;
    CPtl_Mait ptl;
    CVts_Atrt atrt;
    CTxtdt_Mg txt;
    CVmgi(sr_title *o);
    void load(int a) throw(int) __asm__("FUN_08268ee0");
    void load_ut(int a) throw(int) __asm__("FUN_08269120");
    unsigned f20() __asm__("FUN_082692e0");
};

CVmgi::CVmgi(sr_title *o) : CBase(o), mat(o), tt(o), pgci_ut(o), ptl(o), atrt(o), txt(o)
{
}

void CVmgi::load(int a) throw(int)
{
    mat.load(title()->read(a, 0));
    tt.load(title()->read(a, mat.tt_srpt));
    if (mat.pgci_ut)
        pgci_ut.load(title()->read(a, mat.pgci_ut));
    if (mat.ptl_mait)
        ptl.load(title()->read(a, mat.ptl_mait));
    if (mat.vts_atrt)
        atrt.load(title()->read(a, mat.vts_atrt));
    if (mat.txtdt_mg)
        txt.load(title()->read(a, mat.txtdt_mg));
}

void CVmgi::load_ut(int a) throw(int)
{
    if (mat.pgci_ut) {
        CVmgm_Pgci_Ut *t = &pgci_ut;
        int id = t->id;
        if (id != vt_disc_of(title()->get())->pgci_ut)
            t->load(title()->read(a, mat.pgci_ut));
    }
    if (mat.ptl_mait) {
        int id = ptl.id;
        if (id != vt_disc_of(title()->get())->ptl_mait)
            ptl.load(title()->read(a, mat.ptl_mait));
    }
}

unsigned CVmgi::f20()
{
    return mat.x12;
}

extern "C" void FUN_08268d60() __attribute__((alias("_ZN5CVmgiC1EP8sr_title")));
