/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct NvDescRegion {
    unsigned char cc[4];
    unsigned a;
    unsigned b;
    unsigned c;
};

extern template class std::vector<NvDescRegion>;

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

struct CNvDescriptorListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual int OnRegionList(std::vector<NvDescRegion> *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int ParseRegionList(CNvDescriptor *d, std::vector<NvDescRegion> *i);
    int OnRegionList(CNvDescriptor *d) __asm__("FUN_081b4580");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseRegionList(CNvDescriptor *d, std::vector<NvDescRegion> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 6)
        return (int)0x8000000a;
    unsigned n = (len - 2) / 5;
    CNvBitReader br(p + 2, len - 2);
    for (unsigned k = 0; k < n; k++) {
        NvDescRegion r;
        *(unsigned *)r.cc = 0;
        r.a = 0;
        r.b = 0;
        r.c = 0;
        r.cc[0] = br.Read(8);
        r.cc[1] = br.Read(8);
        r.cc[2] = br.Read(8);
        r.a = br.Read(5);
        r.b = br.Read(3);
        r.c = br.Read(8);
        i->push_back(r);
    }
    return 0;
}

int CNvDescriptorParser::OnRegionList(CNvDescriptor *const d)
{
    std::vector<NvDescRegion> info;
    int r = ParseRegionList(d, &info);

    if (listener)
        listener->OnRegionList(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI12NvDescRegionSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c1aa0\n"
        ".global FUN_081b4360\n.set FUN_081b4360, _ZN19CNvDescriptorParser15ParseRegionListEP13CNvDescriptorPSt6vectorI12NvDescRegionSaIS3_EE");
