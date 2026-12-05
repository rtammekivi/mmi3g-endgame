/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#pragma interface
#include <vector>

extern "C" void *memset(void *, int, unsigned) throw();

template <class T> struct CNvArray {
    T *p;
    CNvArray(T *q) : p(q) {}
    ~CNvArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
    operator T *() { return p; }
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

class CNvDescriptor {
public:
    CNvDescriptor();
    CNvDescriptor(const CNvDescriptor &o);
    virtual ~CNvDescriptor();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

typedef std::vector<CNvDescriptor> DescList;

template <> DescList::iterator DescList::erase(DescList::iterator, DescList::iterator);

struct NvDescIaEs {
    unsigned a;
    unsigned b;
    DescList descs;
};

struct NvDescIaSvc5 {
    unsigned a;
    unsigned b;
    unsigned c;
    unsigned d;
    unsigned e;
    DescList descs;
};

struct TsProgram {
    unsigned pid;
    unsigned number;
    unsigned x8;
};

struct TsNitInfo {
    unsigned network_id;
    DescList descs;
    std::vector<NvDescIaEs> ts;
};

struct TsSdtInfo {
    unsigned tsid;
    unsigned onid;
    std::vector<NvDescIaSvc5> services;
};

struct TsPmtInfo {
    TsPmtInfo()
    {
        number = 0;
        x4 = 0;
    }
    unsigned number;
    unsigned x4;
    DescList descs;
    std::vector<NvDescIaEs> es;
};

typedef std::vector<TsProgram> TsProgList;

template <> TsProgList::iterator TsProgList::erase(TsProgList::iterator, TsProgList::iterator)
    __attribute__((nothrow));

struct INvTransportParserOwner;

struct INvTransportParser {
    virtual void key();
    virtual ~INvTransportParser() {}
};

struct INvSectionFilterListener {
    virtual void key();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual ~INvSectionFilterListener() {}
};

class CNvTransportParser;

typedef int (CNvTransportParser::*CNvSectionHandler)(CNvTransportSectionFilter *f);

class CNvTransportParser : public INvTransportParser, public INvSectionFilterListener {
public:
    CNvTransportParser(INvTransportParserOwner *o);
    virtual ~CNvTransportParser();
    virtual int Restart();
    virtual int Start();
    virtual int SetProgram(int number);
    virtual int Input(const unsigned char *buf, unsigned len);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int Init();
    virtual void v11();
    virtual void v12();

    int OnPATSection(CNvTransportSectionFilter *f) __asm__("FUN_081ac760");
    int OnPMTSection(CNvTransportSectionFilter *f) __asm__("FUN_081acd60");
    int OnCATSection(CNvTransportSectionFilter *f) __asm__("FUN_081adc40");
    int OnTSDSection(CNvTransportSectionFilter *f) __asm__("FUN_081adce0");
    int OnNITSection(CNvTransportSectionFilter *f) __asm__("FUN_081add80");
    int OnNITOtherSection(CNvTransportSectionFilter *f) __asm__("FUN_081af000");
    int OnSDTSection(CNvTransportSectionFilter *f) __asm__("FUN_081ae800");
    int OnSDTOtherSection(CNvTransportSectionFilter *f) __asm__("FUN_081af020");
    int OnBATSection(CNvTransportSectionFilter *f) __asm__("FUN_081af040");
    int OnSection0(CNvTransportSectionFilter *f) __asm__("FUN_081af9a0");
    int OnSection1(CNvTransportSectionFilter *f) __asm__("FUN_081afd40");
    int OnSection2(CNvTransportSectionFilter *f) __asm__("FUN_081b00e0");
    int OnSection3(CNvTransportSectionFilter *f) __asm__("FUN_081b0480");
    int OnTDSection(CNvTransportSectionFilter *f) __asm__("FUN_081b0820");
    int OnNoSection(CNvTransportSectionFilter *f) __asm__("FUN_081b08c0");

private:
    CNvArray<INvTsHandler *> m_pids;
    unsigned m_videoPid;
    unsigned m_audioPid;
    unsigned m_pcrPid;
    unsigned m_pid18;
    unsigned m_pid1c;
    unsigned m_audioType;
    long long m_pcr;
    int m_started;
    unsigned m_pid30;
    long long m_first;
    long long m_x3c;
    long long m_last;
    int m_x4c;
    int m_x50;
    int m_x54;
    INvTransportParserOwner *m_listener;
    CNvArray<CNvSectionHandler> m_handlers;
    TsNitInfo m_nit;
    TsSdtInfo m_sdt;
    TsProgList m_progs;
    TsPmtInfo m_pmt;
    unsigned m_patVersion;
    unsigned m_pmtVersion;
    unsigned m_nitVersion;
    unsigned m_sdtVersion;
    unsigned m_eitVersion0;
    unsigned m_eitVersion1;
    unsigned m_eitVersion2;
    unsigned m_eitVersion3;
    int m_hasVideo;
    int m_program;
    int m_mpeg4;
    int m_xe8;
    int m_seamless;
};

__asm__(".set _ZTV18INvTransportParser, 0x082ba144 - 8\n"
        ".set _ZTV24INvSectionFilterListener, 0x082ba26c - 8\n"
        ".set _ZTV18CNvTransportParser, 0x082b9dd4 - 8\n"
        ".set _ZNSt6vectorI13CNvDescriptorSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c04e0\n"
        ".set _ZNSt6vectorI9TsProgramSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c05a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".global FUN_081a8840\n.set FUN_081a8840, _ZN18CNvTransportParserD2Ev\n"
        ".global FUN_081a9aa0\n.set FUN_081a9aa0, _ZN18CNvTransportParserD1Ev\n"
        ".global FUN_081aad00\n.set FUN_081aad00, _ZN18CNvTransportParserD0Ev");

CNvTransportParser::~CNvTransportParser()
{
    for (unsigned i = 0; i <= 0x1fff; i++) {
        INvTsHandler *h = m_pids[i];
        if (h)
            h->Release();
        m_pids[i] = 0;
    }
    m_pmt.descs.clear();
    m_progs.clear();
}
