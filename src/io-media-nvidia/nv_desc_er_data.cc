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

struct NvDescErData {
    unsigned a;
    unsigned b;
    unsigned c;
    std::vector<unsigned char> data;
    NvDescErData() { a = 0; b = 0; c = 0; }
};

extern template class std::vector<NvDescErData>;

struct NvDescErList {
    std::vector<NvDescErData> items;
    NvDescErList() { items.clear(); }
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
    virtual void l59();
    virtual void l60();
    virtual void l61();
    virtual void l62();
    virtual void l63();
    virtual void l64();
    virtual void l65();
    virtual void l66();
    virtual void l67();
    virtual void l68();
    virtual void l69();
    virtual void l70();
    virtual int OnErData(NvDescErList *i);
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
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual int ParseErData(CNvDescriptor *d, NvDescErList *i);
    int OnErData(CNvDescriptor *d) __asm__("FUN_081bf740");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseErData(CNvDescriptor *const d, NvDescErList *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 4)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    for (unsigned k = 2; k < len;) {
        NvDescErData it;
        it.a = br.Read(6);
        unsigned t = br.Read(2);
        it.b = t;
        unsigned n = 0;
        if (t == 0) {
            n = br.Read(8);
            for (unsigned j = 0; j < n; j++)
                it.data.push_back(br.Read(8));
            n++;
        } else if (t == 1) {
            it.c = br.Read(16);
            n = 2;
        }
        k += n + 1;
        i->items.push_back(it);
    }
    return 0;
}

int CNvDescriptorParser::OnErData(CNvDescriptor *const d)
{
    NvDescErList info;
    int r = ParseErData(d, &info);

    if (listener)
        listener->OnErData(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorIhSaIhEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPhS1_EERKh, FUN_081c11c0\n"
        ".set _ZNSt6vectorI12NvDescErDataSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c9f40\n"
        ".global FUN_081bf340\n"
        ".set FUN_081bf340, _ZN19CNvDescriptorParser11ParseErDataEP13CNvDescriptorP12NvDescErList\n"
        ".set _ZNSt6vectorI12NvDescErDataSaIS0_EE5eraseEN9__gnu_cxx17__normal_iteratorIPS0_S2_EES6_, FUN_081c0400");
