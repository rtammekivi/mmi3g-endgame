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

struct NvDescSubcell {
    unsigned id_ext;
    unsigned lat;
    unsigned lon;
    unsigned ext_lat;
    unsigned ext_lon;
};

struct NvDescCell {
    unsigned id;
    unsigned lat;
    unsigned lon;
    unsigned ext_lat;
    unsigned ext_lon;
    std::vector<NvDescSubcell> subcells;
};

extern template class std::vector<NvDescSubcell>;
extern template class std::vector<NvDescCell>;

struct NvDescSubcellFreq {
    unsigned id_ext;
    unsigned freq;
};

extern template class std::vector<NvDescSubcellFreq>;

struct NvDescCellFreq {
    unsigned id;
    unsigned freq;
    std::vector<NvDescSubcellFreq> subcells;
};

extern template class std::vector<NvDescCellFreq>;

template<> NvDescSubcellFreq *std::__uninitialized_copy_aux<std::vector<NvDescSubcellFreq>::const_iterator, NvDescSubcellFreq *>(std::vector<NvDescSubcellFreq>::const_iterator, std::vector<NvDescSubcellFreq>::const_iterator, NvDescSubcellFreq *, __false_type);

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
    virtual int OnCellList(std::vector<NvDescCell> *i);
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
    virtual int ParseCellList(CNvDescriptor *d, std::vector<NvDescCell> *i);
    virtual int ParseCellFreqLink(CNvDescriptor *d, std::vector<NvDescCellFreq> *i);
    int OnCellFreqLink(CNvDescriptor *d) __asm__("FUN_081be860");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseCellFreqLink(CNvDescriptor *const d, std::vector<NvDescCellFreq> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 8)
        return (int)0x8000000a;
    unsigned k = 2;
    CNvBitReader br(p + 2, len - 2);
    while (k < len) {
        NvDescCellFreq it;
        it.id = br.Read(16);
        it.freq = br.Read(32);
        unsigned sl = br.Read(8);
        for (unsigned j = 0; j < sl; j += 5) {
            NvDescSubcellFreq sc;
            sc.id_ext = br.Read(8);
            sc.freq = br.Read(32);
            it.subcells.push_back(sc);
        }
        i->push_back(it);
        k += sl + 7;
    }
    return 0;
}

int CNvDescriptorParser::OnCellFreqLink(CNvDescriptor *const d)
{
    std::vector<NvDescCell> info;
    int r = ParseCellList(d, &info);

    if (listener)
        listener->OnCellList(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".set _ZNSt6vectorI17NvDescSubcellFreqSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c3000\n"
        ".set _ZNSt6vectorI14NvDescCellFreqSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c9880\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK17NvDescSubcellFreqSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c9840\n"
        ".global FUN_081be460\n"
        ".set FUN_081be460, _ZN19CNvDescriptorParser17ParseCellFreqLinkEP13CNvDescriptorPSt6vectorI14NvDescCellFreqSaIS3_EE");
