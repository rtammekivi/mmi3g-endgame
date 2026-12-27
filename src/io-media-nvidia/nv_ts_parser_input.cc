/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <stdlib.h>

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
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_ts_sdt[] __asm__("s_082b9e54");
extern const char s_ts_seamless[] __asm__("s_082b9e5c");
extern const char s_ts_scr[] __asm__("s_082b9e90");

const unsigned char *nv_pes_payload(const unsigned char *p, unsigned *len) throw() __asm__("FUN_081cc960");

struct CNvTransportPacket {
    ~CNvTransportPacket() {}
    int Parse(const unsigned char *buf, unsigned n) __asm__("FUN_081a5a80");
    unsigned error;
    unsigned start;
    unsigned priority;
    unsigned pid;
    unsigned scrambling;
    unsigned afc;
    unsigned cc;
    unsigned af_len;
    unsigned discontinuity;
    unsigned random_access;
    unsigned long long pcr;
    unsigned len;
    const unsigned char *payload;
};

struct CNvTransportSectionFilter {
    void OnPacket(CNvTransportPacket *p) __asm__("FUN_081a6020");
};

struct CNvTsListener {
    virtual int OnVideo(const unsigned char *p, unsigned len, int type, int hasPts, unsigned long long pts,
                        int hasDts, unsigned long long dts, int changed);
    virtual int OnAudio(const unsigned char *p, unsigned len, int type, int hasPts, unsigned long long pts,
                        int hasDts, unsigned long long dts, int changed);
    virtual int OnPcr(unsigned long long pcr);
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual int OnDiscontinuity(long long last, long long pcr);
};

static inline int nv_pes_ts(const unsigned char *p, unsigned long long *t)
{
    int a = *p++;
    unsigned b = *p++ << 8;
    b += *p++;
    unsigned c = *p++ << 8;
    c += *p++;
    if ((b & 1) == 0 || (c & 1) == 0)
        return 0;
    unsigned h = (a & 8) ? 1 : 0;
    unsigned l = ((a & 6) << 29) + (((b >> 1) & 0x7fff) << 15) + (c >> 1);
    *t = (unsigned long long)h << 32 | l;
    return 1;
}

static inline int nv_pes_has_pts(const unsigned char *p)
{
    if (p)
        return (p[7] & 0x80) != 0;
    return 0;
}

static inline int nv_pes_has_dts(const unsigned char *p)
{
    if (p)
        return (p[7] >> 6) & 1;
    return 0;
}

static inline int nv_pes_pts(const unsigned char *p, unsigned long long *t)
{
    if (!nv_pes_has_pts(p))
        return 0;
    return nv_pes_ts(p + 9, t);
}

static inline int nv_pes_dts(const unsigned char *p, unsigned long long *t)
{
    if (!nv_pes_has_dts(p))
        return 0;
    return nv_pes_ts(p + 14, t);
}

struct CNvTransportParser {
    virtual void v0();
    const unsigned char *FindSync(const unsigned char *p, unsigned *len) throw() __asm__("FUN_081ac660");
    int Input(const unsigned char *buf, unsigned len) __asm__("FUN_081abf80");
    int x4;
    CNvTransportSectionFilter **m_pids;
    unsigned m_videoPid;
    unsigned m_audioPid;
    unsigned m_pcrPid;
    int m_pid18;
    int m_pid1c;
    int m_audioType;
    long long m_pcr;
    int m_started;
    int m_pid30;
    long long m_first;
    long long m_x3c;
    long long m_last;
    int x4c;
    char pad50[0x58 - 0x50];
    CNvTsListener *m_listener;
    char pad5c[0xe4 - 0x5c];
    int m_mpeg4;
    int m_xe8;
    int m_seamless;
};

int CNvTransportParser::Input(const unsigned char *buf, unsigned len)
{
    CNvTransportPacket pkt;
    unsigned n = len;
    const unsigned char *p = buf;

    while ((p = FindSync(p, &n)) != 0 && n > 187) {
        if (pkt.Parse(p, n) && pkt.pid != 0x1fff) {
            if (pkt.pid == m_pcrPid && pkt.pcr != 0) {
                if (!m_started) {
                    m_started = 1;
                    m_first = pkt.pcr;
                    m_x3c = 0;
                }
                m_pcr = pkt.pcr;
                if (m_listener)
                    m_listener->OnPcr(pkt.pcr);
                long long diff;
                if (m_pcr > m_last)
                    diff = m_pcr - m_last;
                else
                    diff = m_pcr - m_last + 0x25800000000LL;
                if (m_seamless) {
                    m_seamless = 0;
                    nv_trace_nop(nv_trace_get(), 4, s_ts_seamless, diff);
                    if (m_listener)
                        m_listener->OnDiscontinuity(m_last, m_pcr);
                } else if (diff > 0x80befc0) {
                    nv_trace_nop(nv_trace_get(), 4, s_ts_scr, diff);
                    if (m_listener)
                        m_listener->OnDiscontinuity(m_last, m_pcr);
                }
                m_last = m_pcr;
            }
            if (pkt.pid == m_audioPid || pkt.pid == m_videoPid) {
                int hasDts = 0;
                int hasPts = 0;
                unsigned long long pts = 0;
                unsigned long long dts = 0;
                int changed = 0;
                int video = pkt.pid == m_videoPid;
                if (pkt.start) {
                    hasPts = nv_pes_pts(pkt.payload, &pts);
                    hasDts = nv_pes_dts(pkt.payload, &dts);
                    const unsigned char *q = nv_pes_payload(pkt.payload, &pkt.len);
                    if (q != pkt.payload) {
                        pkt.payload = q;
                        changed = 1;
                    }
                }
                int r = 1;
                if (m_listener) {
                    if (video)
                        r = m_listener->OnVideo(pkt.payload, pkt.len, m_mpeg4 ? 0x10 : 0xe0, hasPts, pts, hasDts,
                                                dts, changed);
                    else
                        r = m_listener->OnAudio(pkt.payload, pkt.len, m_audioType, hasPts, pts, hasDts, dts,
                                                changed);
                }
                if (r < 0)
                    return len - n;
            } else {
                CNvTransportSectionFilter **pids = m_pids;
                if (pids[pkt.pid]) {
                    CNvTransportSectionFilter *f = pids[pkt.pid];
                    f->OnPacket(&pkt);
                }
            }
            if (pkt.pid == 2)
                nv_trace_nop(nv_trace_get(), 3, s_ts_sdt);
        }
        p += 188;
        n -= 188;
    }
    return len - n;
}
