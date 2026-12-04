/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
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
    std::vector<TsProgram> m_progs;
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

__asm__(".set _ZN6CNvCrcC1Eijjiii, FUN_0824b700\n"
        ".set _ZTV25CNvTransportSectionFilter, d_082b9e40\n"
        ".set _ZTV18INvTransportParser, 0x082ba144 - 8\n"
        ".set _ZTV24INvSectionFilterListener, 0x082ba26c - 8\n"
        ".set _ZTV18CNvTransportParser, 0x082b9dd4 - 8\n"
        ".global FUN_081a6400\n.set FUN_081a6400, _ZN18CNvTransportParserC2EP23INvTransportParserOwner\n"
        ".global FUN_081a7220\n.set FUN_081a7220, _ZN18CNvTransportParserC1EP23INvTransportParserOwner");

CNvTransportParser::CNvTransportParser(INvTransportParserOwner *o)
    : m_pids(new INvTsHandler *[0x2000]), m_videoPid(0x1fff), m_audioPid(0x1fff), m_pcrPid(0x1fff),
      m_pid18(0x1fff), m_pid1c(0x1fff), m_audioType(0xc0), m_pcr(0), m_started(0), m_pid30(0x1fff), m_first(0),
      m_x3c(0), m_last(0), m_x4c(1), m_x50(-1), m_x54(1), m_listener(o),
      m_handlers(new CNvSectionHandler[0x2000]), m_patVersion(0xff), m_pmtVersion(0xff), m_nitVersion(0xff),
      m_sdtVersion(0xff), m_eitVersion0(0xff), m_eitVersion1(0xff), m_eitVersion2(0xff), m_eitVersion3(0xff),
      m_hasVideo(0), m_program(-1), m_mpeg4(0), m_xe8(0), m_seamless(0)
{
    char unused[4];
    memset(m_pids, 0, 0x8000);
    m_pids[0] = new CNvTransportSectionFilter(this);
    m_pids[0x1ffb] = new CNvTransportSectionFilter(this);
    m_pids[2] = new CNvTransportSectionFilter(this);
    for (unsigned i = 0; i <= 0x1fff; i++)
        m_handlers[i] = &CNvTransportParser::OnNoSection;
    m_handlers[0] = &CNvTransportParser::OnPATSection;
    m_handlers[1] = &CNvTransportParser::OnCATSection;
    m_handlers[2] = &CNvTransportParser::OnPMTSection;
    m_handlers[3] = &CNvTransportParser::OnTSDSection;
    m_handlers[0x40] = &CNvTransportParser::OnNITSection;
    m_handlers[0x41] = &CNvTransportParser::OnNITOtherSection;
    m_handlers[0x42] = &CNvTransportParser::OnSDTSection;
    m_handlers[0x46] = &CNvTransportParser::OnSDTOtherSection;
    m_handlers[0x4a] = &CNvTransportParser::OnBATSection;
    m_handlers[0x4e] = &CNvTransportParser::OnSection0;
    m_handlers[0x4f] = &CNvTransportParser::OnSection1;
    m_handlers[0x70] = &CNvTransportParser::OnTDSection;
    for (unsigned i = 0x50; i < 0x60; i++)
        m_handlers[i] = &CNvTransportParser::OnSection2;
    for (unsigned i = 0x60; i < 0x70; i++)
        m_handlers[i] = &CNvTransportParser::OnSection3;
}
