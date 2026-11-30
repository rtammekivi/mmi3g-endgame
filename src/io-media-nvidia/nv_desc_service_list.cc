/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

struct NvDescService {
    unsigned id;
    unsigned type;
};

extern template class std::vector<NvDescService>;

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
    virtual int ParseServiceList(CNvDescriptor *d, std::vector<NvDescService> *i);
};

int CNvDescriptorParser::ParseServiceList(CNvDescriptor *d, std::vector<NvDescService> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength() - 2;
    unsigned n = len / 3;

    CNvBitReader br(p + 2, len);
    for (unsigned k = 0; k < n; k++) {
        NvDescService s;
        s.id = 0;
        s.type = 0;
        s.id = br.Read(16);
        s.type = br.Read(8);
        i->push_back(s);
    }
    return 0;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI13NvDescServiceSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c15a0\n"
        ".global FUN_081b35c0\n.set FUN_081b35c0, _ZN19CNvDescriptorParser16ParseServiceListEP13CNvDescriptorPSt6vectorI13NvDescServiceSaIS3_EE");
