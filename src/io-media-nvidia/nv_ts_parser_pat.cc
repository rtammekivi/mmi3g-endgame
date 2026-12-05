/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

extern "C" void *memset(void *, int, unsigned) throw();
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

static inline nv_trace *nv_trace_get2(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_pat_version[] __asm__("s_082b9ec0");
extern const char s_pat_pmt[] __asm__("s_082b9f04");

struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    void Skip(int bits) __asm__("FUN_08231960");
    char d[20];
};

struct CNvCrc {
    CNvCrc(int bits, unsigned poly, unsigned init, int a, int b, int c);
    char d[0x420];
};

struct INvTsHandler {
    virtual void h0();
    virtual void Release();
};

struct CNvTransportSectionFilter : INvTsHandler {
    CNvTransportSectionFilter(void *cb)
        : fill(0), pid(0), cc(0), start(0), table_id(0), syntax(0), length(0), version(0), current(0),
          number(0), last(0), cb(cb), crc(32, 0x4c11db7, 0xffffffff, 0, 0, 0)
    {
        memset(buf, 0, sizeof(buf));
    }
    virtual void key();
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
    void *cb;
    CNvCrc crc;
};

struct TsProgram {
    unsigned pid;
    unsigned number;
    unsigned x8;
};

typedef std::vector<TsProgram> TsProgList;

template <> TsProgList::iterator TsProgList::erase(TsProgList::iterator, TsProgList::iterator)
    __attribute__((nothrow));
template <> void TsProgList::_M_insert_aux(TsProgList::iterator, const TsProgram &);

struct CNvPatListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual int OnPAT(TsProgList *progs);
};

struct CNvTransportParser {
    virtual void v0();
    int OnPATSection(CNvTransportSectionFilter *f);
    int x4;
    INvTsHandler **m_pids;
    int m_pid0c;
    int m_pid10;
    int m_pid14;
    int m_pid18;
    int m_pid1c;
    char pad20[0x58 - 0x20];
    CNvPatListener *m_listener;
    char pad5c[0x90 - 0x5c];
    TsProgList m_progs;
    char pad9c[0xbc - 0x9c];
    unsigned m_patVersion;
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZN6CNvCrcC1Eijjiii, FUN_0824b700\n"
        ".set _ZTV25CNvTransportSectionFilter, d_082b9e40\n"
        ".set _ZNSt6vectorI9TsProgramSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c05a0\n"
        ".set _ZNSt6vectorI9TsProgramSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c0620\n"
        ".global FUN_081ac760\n"
        ".set FUN_081ac760, _ZN18CNvTransportParser12OnPATSectionEP25CNvTransportSectionFilter");

int CNvTransportParser::OnPATSection(CNvTransportSectionFilter *f)
{
    unsigned i = 0;
    unsigned len = f->length;

    if (!f->current || f->version == m_patVersion)
        return 0;
    if (m_patVersion != 0xff && f->version != ((m_patVersion + 1) & 31))
        nv_trace_nop(nv_trace_get(), 3, s_pat_version, m_patVersion, f->version);
    m_patVersion = f->version;
    CNvBitReader br(f->buf + 8, f->fill);
    unsigned n = (len - 9) >> 2;
    m_progs.clear();
    for (i = 0; i < n; i++) {
        TsProgram p;
        p.pid = 0x1fff;
        p.number = 0;
        p.x8 = 0;
        p.number = br.Read(16);
        br.Skip(3);
        p.pid = br.Read(13);
        if (p.number != 0) {
            m_progs.push_back(p);
        } else {
            if (m_pids[p.pid] == 0) {
                m_pids[p.pid] = new CNvTransportSectionFilter(this);
                m_pid1c = p.pid;
            }
        }
    }
    if (m_listener)
        m_listener->OnPAT(&m_progs);
    for (unsigned j = 0; j < m_progs.size(); j++) {
        unsigned pid = m_progs[j].pid;
        if (m_pids[pid] == 0)
            m_pids[pid] = new CNvTransportSectionFilter(this);
        nv_trace_nop(nv_trace_get2(), 3, s_pat_pmt, m_progs[j].pid, j, m_progs[j].number);
    }
    return 0;
}
