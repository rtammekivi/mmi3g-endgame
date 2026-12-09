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

struct NvTsEvent {
    unsigned id;
    unsigned day;
    unsigned month;
    unsigned year;
    unsigned hour;
    unsigned min;
    unsigned sec;
    unsigned duration;
    unsigned running;
    unsigned free_ca;
    DescList descs;
};

typedef std::vector<NvTsEvent> EventList;

struct NvTsSection {
    unsigned tsid;
    unsigned onid;
    unsigned sid;
    unsigned last_table;
    EventList events;
};

extern template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, __gnu_cxx::__normal_iterator<const CNvDescriptor *, DescList>, CNvDescriptor *, __false_type);
template <> DescList::iterator DescList::erase(DescList::iterator, DescList::iterator);
template <> EventList::iterator EventList::erase(EventList::iterator, EventList::iterator);
template <> void DescList::_M_insert_aux(DescList::iterator, const CNvDescriptor &);
template <> void EventList::_M_insert_aux(EventList::iterator, const NvTsEvent &);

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

struct CNvTransportParser {
    int ParseEIT(NvTsSection *s, CNvTransportSectionFilter *f);
};

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZN13CNvDescriptorC1Ev, FUN_08113ac0\n"
        ".set _ZN13CNvDescriptorC1ERKS_, FUN_081139a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".set _ZN13CNvDescriptor3setEjPKv, FUN_08113b80\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c04e0\n"
        ".set _ZNSt6vectorI9NvTsEventSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c0f60\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c35a0\n"
        ".set _ZNSt6vectorI9NvTsEventSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c56c0\n"
        ".global FUN_081af060\n"
        ".set FUN_081af060, _ZN18CNvTransportParser8ParseEITEP11NvTsSectionP25CNvTransportSectionFilter");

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

#define BCD(x) ((((x) >> 4) & 15) * 10 + ((x) & 15))

int CNvTransportParser::ParseEIT(NvTsSection *const s, CNvTransportSectionFilter *f)
{
    __asm__ ("" : "+r" (f));
    unsigned len = f->length;
    CNvBitReader br(f->buf, f->fill);
    br.Skip(24);
    s->sid = br.Read(16);
    br.Skip(24);
    s->tsid = br.Read(16);
    s->onid = br.Read(16);
    br.Skip(8);
    s->last_table = br.Read(8);
    unsigned pos = 14;
    __asm__ ("" : "+r" (pos));
    for (unsigned k = 0; k < s->events.size(); k++)
        s->events[k].descs.clear();
    s->events.clear();
    while (pos < len - 1) {
        NvTsEvent e;
        e.day = 0;
        e.month = 0;
        e.year = 0;
        e.hour = 0;
        e.min = 0;
        e.sec = 0;
        e.duration = 0;
        e.id = br.Read(16);
        unsigned mjd = br.Read(16);
        int y = (int)((mjd - 15078.2) / 365.25);
        int m = (int)((mjd - 14956.1 - (int)(y * 365.25)) / 30.6001);
        e.day = mjd - 14956 - (int)(y * 365.25) - (int)(m * 30.6001);
        int k = m == 14 || m == 15;
        e.year = y + k + 1900;
        e.month = m - 1 - k * 12;
        unsigned t = br.Read(24);
        e.hour = BCD(t >> 16);
        e.min = BCD(t >> 8);
        e.sec = BCD(t);
        unsigned d[3];
        t = br.Read(24);
        d[0] = BCD(t >> 16);
        d[1] = BCD(t >> 8);
        d[2] = BCD(t);
        e.duration = d[0] * 3600 + d[1] * 60 + d[2];
        e.running = br.Read(3);
        e.free_ca = br.Read(1);
        unsigned dl = br.Read(12);
        if (dl != 0) {
            ReadDescs(f->buf + pos + 12, dl, e.descs);
            br.Skip(dl << 3);
        }
        pos += dl + 12;
        s->events.push_back(e);
    }
    return 0;
}
