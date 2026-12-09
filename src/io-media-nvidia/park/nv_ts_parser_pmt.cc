/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 */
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

static inline nv_trace *nv_trace_get2(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_pmt_video[] __asm__("s_082b9f70");
extern const char s_pmt_mpa[] __asm__("s_082b9f54");
extern const char s_pmt_ac3[] __asm__("s_082b9f38");
extern const char s_pmt_pcr[] __asm__("s_082b9f88");
extern const char s_pmt_novideo[] __asm__("s_082b9fa0");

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

struct NvDescIaEs {
    unsigned a;
    unsigned b;
    std::vector<CNvDescriptor> descs;
};

typedef std::vector<CNvDescriptor> DescList;
typedef std::vector<NvDescIaEs> EsList;

extern template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, __gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *, __false_type);
template <> DescList::iterator DescList::erase(DescList::iterator, DescList::iterator);
template <> EsList::iterator EsList::erase(EsList::iterator, EsList::iterator);
template <> void DescList::_M_insert_aux(DescList::iterator, const CNvDescriptor &);
template <> void EsList::_M_insert_aux(EsList::iterator, const NvDescIaEs &);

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
};

struct TsProgram {
    unsigned pid;
    unsigned number;
    unsigned x8;
};

struct TsPmtInfo {
    unsigned number;
    unsigned x4;
    DescList descs;
    EsList es;
};

struct CNvPmtListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual int OnPAT(void *progs);
    virtual int OnPMT(TsPmtInfo *pmt);
};

struct CNvTransportParser {
    virtual void v0();
    int OnPMTSection(CNvTransportSectionFilter *f);
    int x4;
    void **m_pids;
    unsigned m_videoPid;
    unsigned m_audioPid;
    unsigned m_pcrPid;
    int m_pid18;
    int m_pid1c;
    unsigned m_audioId;
    char pad24[0x58 - 0x24];
    CNvPmtListener *m_listener;
    char pad5c[0x90 - 0x5c];
    std::vector<TsProgram> m_progs;
    TsPmtInfo m_pmt;
    unsigned m_patVersion;
    unsigned m_pmtVersion;
    char padc4[0xdc - 0xc4];
    unsigned m_hasVideo;
    unsigned m_program;
    unsigned m_h264;
    unsigned m_pcrSet;
    unsigned m_xec;
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZN13CNvDescriptorC1Ev, FUN_08113ac0\n"
        ".set _ZN13CNvDescriptorC1ERKS_, FUN_081139a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".set _ZN13CNvDescriptor3setEjPKv, FUN_08113b80\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c04e0\n"
        ".set _ZNSt6vectorI10NvDescIaEsSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c0900\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c35a0\n"
        ".set _ZNSt6vectorI10NvDescIaEsSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c3c40\n"
        ".global FUN_081acd60\n"
        ".set FUN_081acd60, _ZN18CNvTransportParser12OnPMTSectionEP25CNvTransportSectionFilter");

static inline void ReadDescs(CNvBitReader &br, const unsigned char *p, unsigned len, DescList &v)
{
    for (unsigned j = 0; j < len;) {
        CNvDescriptor d;
        unsigned dl = p[j + 1];
        d.set(dl + 2, p + j);
        j += dl + 2;
        v.push_back(d);
    }
    br.Skip(len << 3);
}

int CNvTransportParser::OnPMTSection(CNvTransportSectionFilter *f)
{
    unsigned i;
    i = 0;
    unsigned len = f->length;

    if (!f->current)
        { return 0; }
    m_pmtVersion = f->version;
    int found = 0;
    CNvBitReader br(f->buf, f->fill);
    br.Skip(24);
    unsigned number = br.Read(16);
    br.Skip(27);
    unsigned pcr = br.Read(13);
    br.Skip(4);
    unsigned pil = br.Read(12);
    m_pmt.descs.clear();
    if (pil != 0) {
        ReadDescs(br, f->buf + 12, pil, m_pmt.descs);
    }
    if (m_program == 0xffffffff || m_program == number)
        { found = 1; }
    unsigned pos = pil + 12;
    m_pmt.number = number;
    for (unsigned k = 0; k < m_pmt.es.size(); k++)
        { m_pmt.es[k].descs.clear(); }
    m_pmt.es.clear();
    while (pos < len - 1) {
        NvDescIaEs es;
        es.a = br.Read(8);
        br.Skip(3);
        es.b = br.Read(13);
        br.Skip(4);
        unsigned eil = br.Read(12);
        if (eil != 0) {
            ReadDescs(br, f->buf + pos + 5, eil, es.descs);
        }
        pos += eil + 5;
        m_pmt.es.push_back(es);
    }
    int flag = 0;
    __asm__ ("" : "+m" (flag));
    for (i = 0; i < m_pmt.es.size(); i++) {
        if (m_pmt.es[i].a == 1 || m_pmt.es[i].a == 2 || m_pmt.es[i].a == 16 || m_pmt.es[i].a == 27) {
            flag = 1;
            break;
        }
    }
    if (flag) {
        for (unsigned n = 0; n < m_progs.size(); n++)
            if (m_progs[n].pid == f->pid)
                { m_progs[n].x8 = 1; }
    }
    if (m_listener)
        if (flag)
            { m_listener->OnPMT(&m_pmt); }
    int audio = 0;
    __asm__ ("" : "+r" (audio));
    int video = 0;
    if (m_hasVideo == 0)
    if (found)
    if (flag) {
        for (i = 0; i < m_pmt.es.size(); i++) {
            if (__builtin_expect(m_pmt.es[i].a == 1 || m_pmt.es[i].a == 2, 1)) {
                m_videoPid = m_pmt.es[i].b;
                nv_trace_nop(nv_trace_get2(), 3, s_pmt_video, m_videoPid);
                video = 1;
            } else if (m_pmt.es[i].a == 16 || m_pmt.es[i].a == 27) {
                video = 1;
                *(volatile __typeof__(m_h264) *)&m_h264 = 1;
                m_videoPid = m_pmt.es[i].b;
            } else if (m_pmt.es[i].a == 3 || m_pmt.es[i].a == 4) {
                if (!audio) {
                    m_audioPid = m_pmt.es[i].b;
                    m_audioId = 0xc0;
                    nv_trace_nop(nv_trace_get2(), 3, s_pmt_mpa, m_audioPid);
                    audio = 1;
                }
            } else if (m_pmt.es[i].a == 0x81) {
                if (!audio) {
                    m_audioPid = m_pmt.es[i].b;
                    m_audioId = 0xbd;
                    nv_trace_nop(nv_trace_get2(), 3, s_pmt_ac3, m_audioPid);
                    audio = 1;
                }
            }
        }
        m_hasVideo = video;
        if (video) {
            m_program = number;
            m_pcrSet = 1;
            m_pcrPid = pcr;
            nv_trace_nop(nv_trace_get2(), 3, s_pmt_pcr, m_pcrPid);
        }
    }
    if (m_pcrSet == 0) {
        m_pcrSet = 1;
        m_xec = 1;
        m_pcrPid = pcr;
    }
    if (m_hasVideo == 0)
        { nv_trace_nop(nv_trace_get2(), 3, s_pmt_novideo); }
    return 0;
}
