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

struct NvDescLocalTime {
    unsigned country;
    unsigned region;
    unsigned polarity;
    unsigned offset;
    unsigned long long change;
    unsigned next;
    NvDescLocalTime() : country(0), region(0), polarity(0), offset(0), change(0), next(0) {}
};

extern template class std::vector<NvDescLocalTime>;

typedef std::vector<NvDescLocalTime> NvDescLocalTimeOffset;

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
    virtual void l38();
    virtual void l39();
    virtual void l40();
    virtual int OnLocalTimeOffset(NvDescLocalTimeOffset *i);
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
    virtual void v25();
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
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual int ParseLocalTimeOffset(CNvDescriptor *d, NvDescLocalTimeOffset *i);
    int OnLocalTimeOffset(CNvDescriptor *d) __asm__("FUN_081b9860");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseLocalTimeOffset(CNvDescriptor *const d, NvDescLocalTimeOffset *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 14)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    for (unsigned k = 2; k < len;) {
        NvDescLocalTime it;
        it.country = br.Read(24);
        it.region = br.Read(6);
        br.Skip(1);
        it.polarity = br.Read(1);
        it.offset = br.Read(16);
        unsigned long long t = br.Read(32);
        it.change = t << 8 | br.Read(8);
        it.next = br.Read(16);
        k += 13;
        i->push_back(it);
    }
    return 0;
}

int CNvDescriptorParser::OnLocalTimeOffset(CNvDescriptor *const d)
{
    NvDescLocalTimeOffset info;
    int r = ParseLocalTimeOffset(d, &info);

    if (listener)
        listener->OnLocalTimeOffset(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI15NvDescLocalTimeSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c26e0\n"
        ".global FUN_081b9600\n"
        ".set FUN_081b9600, _ZN19CNvDescriptorParser20ParseLocalTimeOffsetEP13CNvDescriptorPSt6vectorI15NvDescLocalTimeSaIS3_EE");
