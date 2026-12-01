/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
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

struct NvDescAc3 {
    unsigned has_type;
    unsigned has_bsid;
    unsigned has_mainid;
    unsigned has_asvc;
    unsigned type;
    unsigned bsid;
    unsigned mainid;
    unsigned asvc;
    std::vector<unsigned char> info;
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
    virtual void l56();
    virtual void l57();
    virtual void l58();
    virtual int OnAc3(NvDescAc3 *i);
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
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual int ParseAc3(CNvDescriptor *d, NvDescAc3 *i);
    int OnAc3(CNvDescriptor *d) __asm__("FUN_081bdae0");

    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseAc3(CNvDescriptor *d, NvDescAc3 *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 2)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    i->has_type = br.Read(1);
    i->has_bsid = br.Read(1);
    i->has_mainid = br.Read(1);
    i->has_asvc = br.Read(1);
    br.Skip(4);
    unsigned k = 3;
    if (i->has_type) {
        i->type = p[k];
        k++;
    }
    if (i->has_bsid) {
        i->bsid = p[k];
        k++;
    }
    if (i->has_mainid) {
        i->mainid = p[k];
        k++;
    }
    if (i->has_asvc) {
        i->asvc = p[k];
        k++;
    }
    for (; k < len; k++)
        i->info.push_back(p[k]);
    return 0;
}
int CNvDescriptorParser::OnAc3(CNvDescriptor *const d)
{
    NvDescAc3 info;
    info.has_type = 0;
    info.has_bsid = 0;
    info.has_mainid = 0;
    info.has_asvc = 0;
    info.type = 0;
    info.bsid = 0;
    info.mainid = 0;
    info.asvc = 0;
    int r = ParseAc3(d, &info);

    if (listener)
        listener->OnAc3(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorIhSaIhEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPhS1_EERKh, FUN_081c11c0\n"
        ".global FUN_081bd860\n"
        ".set FUN_081bd860, _ZN19CNvDescriptorParser8ParseAc3EP13CNvDescriptorP9NvDescAc3");
