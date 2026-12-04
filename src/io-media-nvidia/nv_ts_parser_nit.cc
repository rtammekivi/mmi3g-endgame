/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
#include <vector>

extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
void ft_ts_trace_tcf(void) __asm__("FUN_081c0220");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_nit_version[] __asm__("s_082ba014");

struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    void Skip(int bits) __asm__("FUN_08231960");
    char d[20];
};

class CNvDescriptor {
public:
    CNvDescriptor();
    CNvDescriptor &operator=(const CNvDescriptor &o);
    CNvDescriptor(const CNvDescriptor &o);
    virtual ~CNvDescriptor();
    void set(unsigned len, const void *data);

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef std::vector<CNvDescriptor> DescList;

struct NvDescIaEs2 {
    unsigned a;
    unsigned b;
    DescList descs;
};

typedef std::vector<NvDescIaEs2> TsList;

extern template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, __gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *, __false_type);
template <> DescList::iterator DescList::erase(DescList::iterator, DescList::iterator);
template <> TsList::iterator TsList::erase(TsList::iterator, TsList::iterator);
template <> void DescList::_M_insert_aux(DescList::iterator, const CNvDescriptor &);
template <> void TsList::_M_insert_aux(TsList::iterator, const NvDescIaEs2 &);

struct CNvTransportSectionFilter {
    virtual void h0();
    unsigned char buf[0x1800];
    unsigned fill;
    unsigned pid;
    unsigned cc;
    unsigned start;
    unsigned table_id;
    unsigned syntax;
    unsigned length;
    unsigned version;
    unsigned current;
    unsigned number;
    unsigned last;
};

struct TsNitInfo {
    unsigned network_id;
    DescList descs;
    TsList ts;
};

struct CNvNitListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual int OnNIT(TsNitInfo *nit);
};

struct CNvTransportParser {
    virtual void v0();
    int OnNITSection(CNvTransportSectionFilter *f);
    char pad4[0x58 - 4];
    CNvNitListener *m_listener;
    char pad5c[0x60 - 0x5c];
    TsNitInfo m_nit;
    char pad7c[0xc4 - 0x7c];
    unsigned m_nitVersion;
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZN13CNvDescriptorC1Ev, FUN_08113ac0\n"
        ".set _ZN13CNvDescriptorC1ERKS_, FUN_081139a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".set _ZN13CNvDescriptor3setEjPKv, FUN_08113b80\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c04e0\n"
        ".set _ZNSt6vectorI11NvDescIaEs2SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c0b20\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c35a0\n"
        ".set _ZNSt6vectorI11NvDescIaEs2SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c4520\n"
        ".global FUN_081add80\n"
        ".set FUN_081add80, _ZN18CNvTransportParser12OnNITSectionEP25CNvTransportSectionFilter");

static inline void ReadDescs(DescList &v, const unsigned char *p, unsigned len)
{
    for (unsigned j = 0; j < len;) {
        CNvDescriptor d;
        unsigned dl = p[j + 1];
        d.set(dl + 2, p + j);
        j += dl + 2;
        v.push_back(d);
    }
}

int CNvTransportParser::OnNITSection(CNvTransportSectionFilter *f)
{
    unsigned len = f->length;

    if (!f->current || (f->version == m_nitVersion && f->number == f->last))
        return 0;
    if (m_nitVersion != 0xff && f->version != ((m_nitVersion + 1) & 31))
        nv_trace_nop(nv_trace_get(), 3, s_nit_version, m_nitVersion, f->version);
    m_nitVersion = f->version;
    CNvBitReader br(f->buf, f->fill);
    br.Skip(24);
    m_nit.network_id = br.Read(16);
    br.Skip(28);
    unsigned ndl = br.Read(12);
    m_nit.descs.clear();
    if (ndl != 0) {
        ReadDescs(m_nit.descs, f->buf + 10, ndl);
        br.Skip(ndl << 3);
    }
    br.Skip(16);
    unsigned pos = ndl + 12;
    for (unsigned k = 0; k < m_nit.ts.size(); k++)
        m_nit.ts[k].descs.clear();
    m_nit.ts.clear();
    while (pos < len - 1) {
        NvDescIaEs2 t;
        t.a = 0xffffffff;
        t.b = 0xffffffff;
        t.b = br.Read(16);
        t.a = br.Read(16);
        br.Skip(4);
        unsigned dl = br.Read(12);
        if (dl != 0) {
            ReadDescs(t.descs, f->buf + pos + 6, dl);
            br.Skip(dl << 3);
        }
        pos += dl + 6;
        m_nit.ts.push_back(t);
    }
    if (m_listener)
        m_listener->OnNIT(&m_nit);
    return 0;
}
