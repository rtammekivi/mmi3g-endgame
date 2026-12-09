/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -fno-loop-optimize -fno-cse-skip-blocks */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 memcpy=0x0804524c */
#include <vector>
#include <string.h>

struct NvDescLang {
    unsigned code;
    unsigned type;
    char lang[4];
};

extern template class std::vector<NvDescLang>;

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
    virtual int ParseLanguage(CNvDescriptor *d, std::vector<NvDescLang> *i);
};

int CNvDescriptorParser::ParseLanguage(CNvDescriptor *d, std::vector<NvDescLang> *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength() - 2;

    CNvBitReader br(p, len);
    unsigned n = len / 4;
    unsigned char *q = p;
    p += 2;
    for (unsigned k = 0; k < n; k++) {
        NvDescLang l;
        *(int *)l.lang = 0;
        l.code = 0;
        l.type = 0;
        memcpy(l.lang, q, 3);
        q += 4;
        l.code = br.Read(24);
        l.type = br.Read(8);
        i->push_back(l);
    }
    return 0;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI10NvDescLangSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c12c0\n"
        ".global FUN_081b20a0\n.set FUN_081b20a0, _ZN19CNvDescriptorParser13ParseLanguageEP13CNvDescriptorPSt6vectorI10NvDescLangSaIS3_EE");
