/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__("_ZTV7nv_base = d_082a60b8");
__asm__("_ZTV6nv_obj = d_082a5ec8");
__asm__(".global FUN_080a3460\n.set FUN_080a3460, _ZN6nv_objC2Ev");
__asm__(".global FUN_080a3680\n.set FUN_080a3680, _ZN6nv_objC1Ev");

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

extern const char s_mixer[] __asm__("s_082a5f28");
extern const char s_init[] __asm__("s_082a5f34");
extern const char s_fini[] __asm__("s_082a5f3c");
extern const char s_gain[] __asm__("s_082a5f44");
extern const char s_max_delay[] __asm__("s_082a5f50");
extern const char s_delay[] __asm__("s_082a5f5c");
extern const char s_out_conf[] __asm__("s_082a5f68");
extern const char s_dtcp[] __asm__("s_082a5f80");
extern const char s_sad[] __asm__("s_082a5f88");
extern const char s_route[] __asm__("s_082a5f98");
extern const char s_wait[] __asm__("s_082a5fa0");

struct nv_base {
    virtual void key();
    virtual ~nv_base() {}
};

struct nv_obj_slot {
    int a, b, c, d, e;
    nv_obj_slot() : a(0), b(0), c(0), d(0), e(0) {}
};

struct nv_obj : nv_base {
    virtual void key();
    virtual ~nv_obj();
    nv_obj();
    int x4;
    int x8;
    int x12;
    nv_obj_slot slot[5];
    INvProfiler *m_prof;
    int m_id;
};

nv_obj::nv_obj() : x4(0), x8(0), x12(0), m_prof(nv_profiler()), m_id(-1)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_mixer, &m_id))) {
            m_prof->SetCount(m_id, 10);
            m_prof->SetName(m_id, 0, s_init);
            m_prof->SetName(m_id, 1, s_fini);
            m_prof->SetName(m_id, 2, s_gain);
            m_prof->SetName(m_id, 3, s_max_delay);
            m_prof->SetName(m_id, 4, s_delay);
            m_prof->SetName(m_id, 5, s_out_conf);
            m_prof->SetName(m_id, 6, s_dtcp);
            m_prof->SetName(m_id, 7, s_sad);
            m_prof->SetName(m_id, 8, s_route);
            m_prof->SetName(m_id, 9, s_wait);
            m_prof->Enable(m_id, 9);
        }
    }
}
