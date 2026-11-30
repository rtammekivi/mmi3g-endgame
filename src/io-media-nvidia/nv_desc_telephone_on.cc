/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

extern template class std::vector<unsigned char>;

class CNvDescriptor;

struct NvDescTelephone {
    unsigned foreign;
    unsigned type;
    std::vector<unsigned char> country;
    std::vector<unsigned char> intl_area;
    std::vector<unsigned char> op;
    std::vector<unsigned char> national_area;
    std::vector<unsigned char> core;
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
    virtual int OnTelephone(NvDescTelephone *i);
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
    virtual int ParseTelephone(CNvDescriptor *d, NvDescTelephone *i);
    int OnTelephone(CNvDescriptor *d) __asm__("FUN_081b91e0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::OnTelephone(CNvDescriptor *const d)
{
    NvDescTelephone info;
    info.foreign = 0;
    info.type = 0;
    int r = ParseTelephone(d, &info);

    if (listener)
        listener->OnTelephone(&info);
    return r;
}
