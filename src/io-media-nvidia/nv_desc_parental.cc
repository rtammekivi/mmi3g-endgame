/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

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

struct NvDescRating {
    unsigned country;
    unsigned rating;
    NvDescRating() : country(0), rating(0) {}
};

extern template class std::vector<NvDescRating>;

struct NvDescRegion {
    unsigned char cc[4];
    unsigned a;
    unsigned b;
    unsigned c;
};

extern template class std::vector<NvDescRegion>;

typedef std::vector<NvDescRating> NvDescParental;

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
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
    virtual void l30();
    virtual void l31();
    virtual void l32();
    virtual void l33();
    virtual void l34();
    virtual void l35();
    virtual void l36();
    virtual void l37();
    virtual int OnParental(NvDescParental *i);
    virtual int OnRegionList2(std::vector<NvDescRegion> *i);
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual int ParseParental(CNvDescriptor *d, NvDescParental *i);
    int OnParental(CNvDescriptor *d) __asm__("FUN_081b8a80");
    int OnRegionList2(CNvDescriptor *d) __asm__("FUN_081b8c00");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseParental(CNvDescriptor *const d, NvDescParental *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 5)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    unsigned n = (len - 2) >> 2;
    for (unsigned k = 0; k < n; k++) {
        NvDescRating it;
        it.country = br.Read(24);
        it.rating = br.Read(8);
        i->push_back(it);
    }
    return 0;
}

int CNvDescriptorParser::OnParental(CNvDescriptor *const d)
{
    NvDescParental info;
    int r = ParseParental(d, &info);

    if (listener)
        listener->OnParental(&info);
    return r;
}

int CNvDescriptorParser::OnRegionList2(CNvDescriptor *const d)
{
    std::vector<NvDescRegion> info;
    int r = ParseRegionList(d, &info);

    if (listener)
        listener->OnRegionList2(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI12NvDescRatingSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c2360\n"
        ".global FUN_081b88c0\n"
        ".set FUN_081b88c0, _ZN19CNvDescriptorParser13ParseParentalEP13CNvDescriptorPSt6vectorI12NvDescRatingSaIS3_EE");
