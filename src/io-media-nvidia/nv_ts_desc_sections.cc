/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class CNvDescriptor {
public:
    virtual ~CNvDescriptor();
private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

struct NvTsEntry {
    unsigned v[10];
    std::vector<CNvDescriptor> descs;
};

struct NvTsSection {
    unsigned a;
    unsigned b;
    unsigned c;
    unsigned d;
    std::vector<NvTsEntry> entries;
    NvTsSection() { c = 0; b = 0; a = 0; }
};

struct CNvTransportSectionFilter {
    char pad[0x1820];
    unsigned version;
};

struct CNvTransportListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual int OnSection0(NvTsSection *s);
    virtual int OnSection2(NvTsSection *s);
    virtual int OnSection1(NvTsSection *s);
    virtual int OnSection3(NvTsSection *s);
};

struct CNvTransportParser {
    char pad0[0x58];
    CNvTransportListener *listener;
    char pad5c[0xcc - 0x5c];
    unsigned version[4];
    int Parse(NvTsSection *s, CNvTransportSectionFilter *f) __asm__("FUN_081af060");
    int OnSection0(CNvTransportSectionFilter *f) __asm__("FUN_081af9a0");
    int OnSection1(CNvTransportSectionFilter *f) __asm__("FUN_081afd40");
    int OnSection2(CNvTransportSectionFilter *f) __asm__("FUN_081b00e0");
    int OnSection3(CNvTransportSectionFilter *f) __asm__("FUN_081b0480");
};

int CNvTransportParser::OnSection0(CNvTransportSectionFilter *f)
{
    NvTsSection info;
    version[0] = f->version;
    int r = Parse(&info, f);

    if (listener)
        listener->OnSection0(&info);
    return r;
}

int CNvTransportParser::OnSection1(CNvTransportSectionFilter *f)
{
    NvTsSection info;
    version[1] = f->version;
    int r = Parse(&info, f);

    if (listener)
        listener->OnSection1(&info);
    return r;
}

int CNvTransportParser::OnSection2(CNvTransportSectionFilter *f)
{
    NvTsSection info;
    version[2] = f->version;
    int r = Parse(&info, f);

    if (listener)
        listener->OnSection2(&info);
    return r;
}

int CNvTransportParser::OnSection3(CNvTransportSectionFilter *f)
{
    NvTsSection info;
    version[3] = f->version;
    int r = Parse(&info, f);

    if (listener)
        listener->OnSection3(&info);
    return r;
}
