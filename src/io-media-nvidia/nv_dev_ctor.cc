/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV6fo_dev, 0x082b84d4 - 8");
__asm__(".set _ZTV5fo_i0, 0x082b89cc - 8");
__asm__(".set _ZTV5fo_i1, 0x082ae54c - 8");
__asm__(".set _ZTV5fo_i2, 0x082b8a80 - 8");
__asm__(".set _ZTV5fo_i3, 0x082b896c - 8");
__asm__(".set _ZTV5fo_i4, 0x082a9b2c - 8");
__asm__(".set _ZTV5fo_i5, 0x082b8950 - 8");
__asm__(".set _ZTV7fo_list, 0x082b898c - 8");
__asm__(".set _ZTV8fo_lists, 0x082b9550 - 8");
__asm__(".set _ZN8fo_nodesD1Ev, FUN_0819b1a0");
__asm__(".set _ZN7fo_baseC1EP5fo_i1ii, FUN_0819ffa0");
__asm__(".set _ZN7fo_baseD1Ev, FUN_081a0500");
__asm__(".set _ZN8fo_listsC1Ev, FUN_08198d60");
__asm__(".set _ZN7fo_m23cC1Ev, FUN_08194c80");
__asm__(".set _ZN7fo_m23cD1Ev, FUN_08195440");
__asm__(".set _ZN7fo_m3e4C1Ev, FUN_080de7a0");
__asm__(".set _ZN7fo_m3e4D1Ev, FUN_080de800");
__asm__(".set _ZN7fo_m400C1Ev, FUN_080e0400");
__asm__(".set _ZN7fo_m400D1Ev, FUN_080e0460");
__asm__(".set _ZN7fo_m428C1Ev, FUN_081928e0");
__asm__(".set _ZN7fo_m428D1Ev, FUN_08192d80");
__asm__(".global FUN_08185e00\n.set FUN_08185e00, _ZN6fo_devC2Ev\n"
        ".global FUN_08186500\n.set FUN_08186500, _ZN6fo_devC1Ev");

extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

extern const char s_dv_m_pt[] __asm__("s_082b8650");
extern const char s_dv_fmt[] __asm__("s_082b8658");
extern const char s_dv_nvptr_h[] __asm__("s_082b8678");
extern const char s_dv_name[] __asm__("s_082b8690");
extern const char s_dv_0[] __asm__("s_082b869c");
extern const char s_dv_1[] __asm__("s_082b86ac");
extern const char s_dv_2[] __asm__("s_082b86bc");
extern const char s_dv_3[] __asm__("s_082b86cc");
extern const char s_dv_4[] __asm__("s_082b86d4");
extern const char s_dv_5[] __asm__("s_082b86dc");
extern const char s_dv_6[] __asm__("s_082b86e4");
extern const char s_dv_7[] __asm__("s_082b86f0");
extern const char s_dv_8[] __asm__("s_082b8700");
extern const char s_dv_9[] __asm__("s_082b8710");
extern const char s_dv_10[] __asm__("s_082b8720");
extern const char s_dv_11[] __asm__("s_082b872c");
extern const char s_dv_12[] __asm__("s_082b8738");
extern const char s_dv_13[] __asm__("s_082b874c");
extern const char s_dv_14[] __asm__("s_082b8760");
extern const char s_dv_15[] __asm__("s_082b8770");
extern const char s_dv_16[] __asm__("s_082b8780");
extern const char s_dv_18[] __asm__("s_082b8794");
extern const char s_dv_19[] __asm__("s_082b879c");
extern const char s_dv_20[] __asm__("s_082b87a8");
extern const char s_dv_21[] __asm__("s_082b87b8");
extern const char s_dv_22[] __asm__("s_082b87c4");
extern const char s_dv_23[] __asm__("s_082b87d0");
extern const char s_dv_24[] __asm__("s_082b87dc");
extern const char s_dv_25[] __asm__("s_082b87ec");
extern const char s_dv_26[] __asm__("s_082b87f4");
extern const char s_dv_27[] __asm__("s_082b8804");
extern const char s_dv_28[] __asm__("s_082b8818");
extern const char s_dv_30[] __asm__("s_082b8828");
extern const char s_dv_31[] __asm__("s_082b8834");
extern const char s_dv_32[] __asm__("s_082b8840");
extern const char s_dv_33[] __asm__("s_082b8850");
extern const char s_dv_34[] __asm__("s_082b885c");
extern const char s_dv_35[] __asm__("s_082b8868");
extern const char s_dv_36[] __asm__("s_082b8878");
extern const char s_dv_37[] __asm__("s_082b8884");
extern const char s_dv_38[] __asm__("s_082b8890");
extern const char s_dv_39[] __asm__("s_082b88a0");

#define V4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define V16(p) V4(p##a) V4(p##b) V4(p##c) V4(p##d)

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct fo_i0 {
    virtual void k();
    virtual ~fo_i0() {}
};

struct fo_i1 {
    virtual void k();
    virtual ~fo_i1() {}
    V4(x)
};

struct fo_i2 {
    virtual void k();
    virtual ~fo_i2() {}
};

struct fo_i3 {
    virtual void k();
    virtual ~fo_i3() {}
    virtual void x0(), x1(), x2();
};

struct fo_i4 {
    virtual void k();
    virtual ~fo_i4() {}
    virtual void x0(), x1();
};

struct fo_i5 {
    virtual void k();
    virtual ~fo_i5() {}
};

struct fo_base {
    fo_base(fo_i1 *cb, int a, int b);
    ~fo_base();
    int d;
};

struct fo_list {
    virtual void k();
    ~fo_list() {}
};

struct fo_nodes {
    ~fo_nodes();
    int d;
};

struct fo_lists : fo_list {
    fo_lists();
    virtual void k2();
    ~fo_lists() {}
    fo_nodes nodes;
};

struct fo_m23c {
    fo_m23c();
    ~fo_m23c();
    int d;
};

struct fo_ref {
    virtual void r0();
    virtual void Release();
};

int NvAvSyncCreate(fo_ref **p) __asm__("FUN_08179f40");

struct fo_ptr {
    fo_ref *m_pT;
    fo_ptr() : m_pT(0) {}
    ~fo_ptr()
    {
        fo_ref *t = m_pT;
        if (t) {
            m_pT = 0;
            t->Release();
        }
    }
    fo_ref **operator&()
    {
        (!m_pT) || (fprintf(_Stderr, s_dv_fmt, s_dv_nvptr_h, 106, s_dv_m_pt) && --*(volatile int *)0);
        return &m_pT;
    }
};

struct fo_m3e4 {
    fo_m3e4();
    ~fo_m3e4();
    int d;
};

struct fo_m400 {
    fo_m400();
    ~fo_m400();
    int d;
};

struct fo_m428 {
    fo_m428();
    ~fo_m428();
    int d;
};

struct fo_dev : fo_i0, fo_i1, fo_i2, fo_i3, fo_i4, fo_i5 {
    int x18;
    int x1c;
    fo_base base;
    char pad24[0x214 - 0x24];
    int x214;
    fo_lists lists;
    char pad220[0x23c - 0x220];
    fo_m23c m23c;
    char pad240[0x3e0 - 0x240];
    fo_ptr ptr;
    fo_m3e4 m3e4;
    char pad3e8[0x400 - 0x3e8];
    fo_m400 m400;
    char pad404[0x428 - 0x404];
    fo_m428 m428;
    char pad42c[0x117c - 0x42c];
    int x117c;
    INvProfiler *m_prof;
    int m_id;
    fo_dev();
    virtual void key();
    virtual ~fo_dev();
    V16(a) V16(b) V16(c) V4(d)
    virtual void e0(), e1(), e2();
};

fo_dev::fo_dev()
    : x18(0), x1c(0), base(this, 0x800, 0x800), x214(0), m_prof(nv_profiler()), m_id(-1)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_dv_name, &m_id))) {
            m_prof->SetCount(m_id, 40);
            m_prof->SetName(m_id, 0, s_dv_0);
            m_prof->SetName(m_id, 1, s_dv_1);
            m_prof->SetName(m_id, 2, s_dv_2);
            m_prof->SetName(m_id, 3, s_dv_3);
            m_prof->SetName(m_id, 4, s_dv_4);
            m_prof->SetName(m_id, 5, s_dv_5);
            m_prof->SetName(m_id, 6, s_dv_6);
            m_prof->SetName(m_id, 7, s_dv_7);
            m_prof->SetName(m_id, 8, s_dv_8);
            m_prof->SetName(m_id, 9, s_dv_9);
            m_prof->SetName(m_id, 10, s_dv_10);
            m_prof->SetName(m_id, 11, s_dv_11);
            m_prof->SetName(m_id, 12, s_dv_12);
            m_prof->SetName(m_id, 13, s_dv_13);
            m_prof->SetName(m_id, 14, s_dv_14);
            m_prof->SetName(m_id, 15, s_dv_15);
            m_prof->SetName(m_id, 16, s_dv_16);
            m_prof->SetName(m_id, 18, s_dv_18);
            m_prof->SetName(m_id, 19, s_dv_19);
            m_prof->SetName(m_id, 20, s_dv_20);
            m_prof->SetName(m_id, 21, s_dv_21);
            m_prof->SetName(m_id, 22, s_dv_22);
            m_prof->SetName(m_id, 23, s_dv_23);
            m_prof->SetName(m_id, 24, s_dv_24);
            m_prof->SetName(m_id, 25, s_dv_25);
            m_prof->SetName(m_id, 26, s_dv_26);
            m_prof->SetName(m_id, 27, s_dv_27);
            m_prof->SetName(m_id, 28, s_dv_28);
            m_prof->SetName(m_id, 30, s_dv_30);
            m_prof->SetName(m_id, 31, s_dv_31);
            m_prof->SetName(m_id, 32, s_dv_32);
            m_prof->SetName(m_id, 33, s_dv_33);
            m_prof->SetName(m_id, 34, s_dv_34);
            m_prof->SetName(m_id, 35, s_dv_35);
            m_prof->SetName(m_id, 36, s_dv_36);
            m_prof->SetName(m_id, 37, s_dv_37);
            m_prof->SetName(m_id, 38, s_dv_38);
            m_prof->SetName(m_id, 39, s_dv_39);
            m_prof->Enable(m_id, 39);
        }
    }
    NvAvSyncCreate(&ptr);
}
