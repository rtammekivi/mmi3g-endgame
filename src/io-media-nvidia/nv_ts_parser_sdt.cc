/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
#include <vector>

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

struct NvDescIaSvc5 {
    unsigned a;
    unsigned b;
    unsigned c;
    unsigned d;
    unsigned e;
    DescList descs;
};

typedef std::vector<NvDescIaSvc5> SvcList;

extern template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, __gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *, __false_type);
template <> DescList::iterator DescList::erase(DescList::iterator, DescList::iterator);
template <> SvcList::iterator SvcList::erase(SvcList::iterator, SvcList::iterator);
template <> void DescList::_M_insert_aux(DescList::iterator, const CNvDescriptor &);
template <> void SvcList::_M_insert_aux(SvcList::iterator, const NvDescIaSvc5 &);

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

struct TsSdtInfo {
    unsigned tsid;
    unsigned onid;
    SvcList services;
};

struct CNvSdtListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual int OnSDT(TsSdtInfo *sdt);
};

struct CNvTransportParser {
    virtual void v0();
    int OnSDTSection(CNvTransportSectionFilter *f);
    char pad4[0x58 - 4];
    CNvSdtListener *m_listener;
    char pad5c[0x7c - 0x5c];
    TsSdtInfo m_sdt;
    char pad90[0xc8 - 0x90];
    unsigned m_sdtVersion;
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZN13CNvDescriptorC1Ev, FUN_08113ac0\n"
        ".set _ZN13CNvDescriptorC1ERKS_, FUN_081139a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".set _ZN13CNvDescriptor3setEjPKv, FUN_08113b80\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c04e0\n"
        ".set _ZNSt6vectorI12NvDescIaSvc5SaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c0d40\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c35a0\n"
        ".set _ZNSt6vectorI12NvDescIaSvc5SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c4e00\n"
        ".global FUN_081ae800\n"
        ".set FUN_081ae800, _ZN18CNvTransportParser12OnSDTSectionEP25CNvTransportSectionFilter");

static inline void ReadDescs(const unsigned char *p, unsigned len, DescList &v)
{
    for (unsigned j = 0; j < len;) {
        CNvDescriptor d;
        unsigned dl = p[j + 1];
        d.set(dl + 2, p + j);
        j += dl + 2;
        v.push_back(d);
    }
}

int CNvTransportParser::OnSDTSection(CNvTransportSectionFilter *f)
{
    unsigned len = f->length;

    if (!f->current || (f->version == m_sdtVersion && f->number == f->last))
        return 0;
    m_sdtVersion = f->version;
    CNvBitReader br(f->buf, f->fill);
    br.Skip(24);
    m_sdt.tsid = br.Read(16);
    br.Skip(24);
    m_sdt.onid = br.Read(16);
    br.Skip(8);
    unsigned pos = 11;
    for (unsigned k = 0; k < m_sdt.services.size(); k++)
        m_sdt.services[k].descs.clear();
    m_sdt.services.clear();
    while (pos < len - 1) {
        NvDescIaSvc5 s;
        s.a = 0xffffffff;
        s.e = 0;
        s.b = 0;
        s.c = 0;
        s.d = 0;
        s.a = br.Read(16);
        br.Skip(6);
        s.c = br.Read(1) != 0;
        s.b = br.Read(1) != 0;
        s.d = br.Read(3);
        s.e = br.Read(1) != 0;
        unsigned dl = br.Read(12);
        if (dl != 0) {
            ReadDescs(f->buf + pos + 5, dl, s.descs);
            br.Skip(dl << 3);
        }
        pos += dl + 5;
        m_sdt.services.push_back(s);
    }
    if (m_listener)
        m_listener->OnSDT(&m_sdt);
    return 0;
}
