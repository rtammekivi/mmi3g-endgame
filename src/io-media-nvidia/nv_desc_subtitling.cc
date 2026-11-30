/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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

struct NvDescSubtitle {
    unsigned char lang[4];
    unsigned type;
    unsigned comp_page;
    unsigned anc_page;
    NvDescSubtitle() { *(unsigned *)lang = 0; type = 0; comp_page = 0; anc_page = 0; }
};

extern template class std::vector<NvDescSubtitle>;

typedef std::vector<NvDescSubtitle> NvDescSubtitling;

struct CNvDescriptorListener {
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
    virtual void v52();
    virtual int ParseSubtitling(CNvDescriptor *d, NvDescSubtitling *i);

    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseSubtitling(CNvDescriptor *const d, NvDescSubtitling *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 9)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    unsigned k = 2;
    while (k < len) {
        NvDescSubtitle it;
        it.lang[0] = br.Read(8);
        it.lang[1] = br.Read(8);
        it.lang[2] = br.Read(8);
        it.type = br.Read(8);
        it.comp_page = br.Read(16);
        it.anc_page = br.Read(16);
        k += 8;
        i->push_back(it);
    }
    return 0;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI14NvDescSubtitleSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c2a20\n"
        ".global FUN_081b99e0\n"
        ".set FUN_081b99e0, _ZN19CNvDescriptorParser15ParseSubtitlingEP13CNvDescriptorPSt6vectorI14NvDescSubtitleSaIS3_EE");
