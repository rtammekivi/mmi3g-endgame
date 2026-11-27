/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 memcpy=0x0804524c */
#include <vector>
void *ft_memcpy(void *d, const void *s, unsigned n) __asm__("memcpy");

extern template class std::vector<unsigned char>;

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescTsDesc {
    unsigned len;
    unsigned char data[3];
};

struct NvDescDsng {
    unsigned len;
    std::vector<unsigned char> data;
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
    virtual void l41();
    virtual void l42();
    virtual void l43();
    virtual void l44();
    virtual void l45();
    virtual void l46();
    virtual void l47();
    virtual void l48();
    virtual void l49();
    virtual void l50();
    virtual void l51();
    virtual void l52();
    virtual void l53();
    virtual void l54();
    virtual void l55();
    virtual int OnTsDesc(NvDescTsDesc *i);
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
    virtual int ParseTsDesc(CNvDescriptor *d, NvDescTsDesc *i);
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual int ParseDsng(CNvDescriptor *d, NvDescDsng *i);
    int OnTsDesc(CNvDescriptor *d) __asm__("FUN_081bd440");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseTsDesc(CNvDescriptor *d, NvDescTsDesc *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 2)
        return (int)0x8000000a;
    i->len = len;
    ft_memcpy(i->data, p, len);
    return 0;
}

int CNvDescriptorParser::OnTsDesc(CNvDescriptor *d)
{
    NvDescTsDesc info;
    info.len = 0;
    info.data[0] = info.data[1] = info.data[2] = 0;
    int r = ParseTsDesc(d, &info);

    if (listener)
        listener->OnTsDesc(&info);
    return r;
}

int CNvDescriptorParser::ParseDsng(CNvDescriptor *d, NvDescDsng *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    i->len = len;
    for (unsigned k = 0; k < len; k++)
        i->data.push_back(p[k + 2]);
    return 0;
}

__asm__(".set _ZNSt6vectorIhSaIhEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPhS1_EERKh, FUN_081c11c0\n"
        ".global FUN_081bd3e0\n"
        ".set FUN_081bd3e0, _ZN19CNvDescriptorParser11ParseTsDescEP13CNvDescriptorP12NvDescTsDesc\n"
        ".global FUN_081bd4c0\n"
        ".set FUN_081bd4c0, _ZN19CNvDescriptorParser9ParseDsngEP13CNvDescriptorP10NvDescDsng");
