/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

extern template class std::vector<unsigned char>;

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    void Skip(int bits) __asm__("FUN_08231960");
    char d[20];
};

struct NvDescVideoStream {
    int v[8];
};

struct NvDescAudioStream {
    int v[4];
};

struct NvDescHierarchy {
    int v[4];
};

struct NvDescRegistration {
    unsigned format;
    std::vector<unsigned char> info;
};

struct NvDescAlignment {
    int type;
};

struct NvDescBgGrid {
    int v[3];
};

struct NvDescVideoWindow {
    int v[3];
};

struct NvDescCA {
    unsigned system;
    unsigned pid;
    std::vector<unsigned char> priv;
};

struct CNvDescriptorListener {
    virtual int OnVideoStream(NvDescVideoStream *i);
    virtual int OnAudioStream(NvDescAudioStream *i);
    virtual int OnHierarchy(NvDescHierarchy *i);
    virtual int OnRegistration(NvDescRegistration *i);
    virtual int OnAlignment(NvDescAlignment *i);
    virtual int OnBgGrid(NvDescBgGrid *i);
    virtual int OnVideoWindow(NvDescVideoWindow *i);
    virtual int OnCA(NvDescCA *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual int Parse(CNvDescriptor *d);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int ParseVideoStream(CNvDescriptor *d, NvDescVideoStream *i);
    virtual int ParseAudioStream(CNvDescriptor *d, NvDescAudioStream *i);
    virtual int ParseHierarchy(CNvDescriptor *d, NvDescHierarchy *i);
    virtual int ParseRegistration(CNvDescriptor *d, NvDescRegistration *i);
    virtual int ParseAlignment(CNvDescriptor *d, NvDescAlignment *i);
    virtual int ParseBgGrid(CNvDescriptor *d, NvDescBgGrid *i);
    virtual int ParseVideoWindow(CNvDescriptor *d, NvDescVideoWindow *i);
    virtual int ParseCA(CNvDescriptor *d, NvDescCA *i);
    int OnVideoStream(CNvDescriptor *d) __asm__("FUN_081b11e0");
    int OnAudioStream(CNvDescriptor *d) __asm__("FUN_081b13c0");
    int OnHierarchy(CNvDescriptor *d) __asm__("FUN_081b15c0");
    int OnRegistration(CNvDescriptor *d) __asm__("FUN_081b17e0");
    int OnAlignment(CNvDescriptor *d) __asm__("FUN_081b19a0");
    int OnBgGrid(CNvDescriptor *d) __asm__("FUN_081b1b60");
    int OnVideoWindow(CNvDescriptor *d) __asm__("FUN_081b1d20");
    int OnCA(CNvDescriptor *d) __asm__("FUN_081b1f40");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseBgGrid(CNvDescriptor *d, NvDescBgGrid *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 5)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    i->v[0] = br.Read(14);
    i->v[1] = br.Read(14);
    i->v[2] = br.Read(4);
    return 0;
}

int CNvDescriptorParser::OnBgGrid(CNvDescriptor *d)
{
    NvDescBgGrid info;
    info.v[0] = 0;
    info.v[1] = 0;
    info.v[2] = 0;
    int r = ParseBgGrid(d, &info);

    if (listener)
        listener->OnBgGrid(&info);
    return r;
}

int CNvDescriptorParser::ParseVideoWindow(CNvDescriptor *d, NvDescVideoWindow *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 5)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    i->v[0] = br.Read(14);
    i->v[1] = br.Read(14);
    i->v[2] = br.Read(4);
    return 0;
}

int CNvDescriptorParser::OnVideoWindow(CNvDescriptor *d)
{
    NvDescVideoWindow info;
    info.v[0] = 0;
    info.v[1] = 0;
    info.v[2] = 0;
    int r = ParseVideoWindow(d, &info);

    if (listener)
        listener->OnVideoWindow(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorIhSaIhEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPhS1_EERKh, FUN_081c11c0\n"
        ".global FUN_081b1a00\n.set FUN_081b1a00, _ZN19CNvDescriptorParser11ParseBgGridEP13CNvDescriptorP12NvDescBgGrid\n"
        ".global FUN_081b1bc0\n.set FUN_081b1bc0, _ZN19CNvDescriptorParser16ParseVideoWindowEP13CNvDescriptorP17NvDescVideoWindow");
