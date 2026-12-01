/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescTypedItem {
    unsigned flag;
    unsigned value;
};

extern template class std::vector<NvDescTypedItem>;

struct NvDescTypedEntry {
    unsigned type;
    std::vector<NvDescTypedItem> items;
};

extern template class std::vector<NvDescTypedEntry>;

template<> NvDescTypedItem *std::__uninitialized_copy_aux<std::vector<NvDescTypedItem>::const_iterator, NvDescTypedItem *>(std::vector<NvDescTypedItem>::const_iterator, std::vector<NvDescTypedItem>::const_iterator, NvDescTypedItem *, __false_type);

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
    virtual int OnTypedList(std::vector<NvDescTypedEntry> *i);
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
    virtual int ParseTypedList(CNvDescriptor *d, std::vector<NvDescTypedEntry> *i);
    int OnTypedList(CNvDescriptor *d) __asm__("FUN_081b40c0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseTypedList(CNvDescriptor *const d, std::vector<NvDescTypedEntry> *const i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 3)
        return (int)0x8000000a;
    for (unsigned k = 2; k < len;) {
        NvDescTypedEntry e;
        e.type = p[k++];
        unsigned n = p[k++];
        if (e.type - 1 <= 6 && e.type != 3) {
            for (unsigned j = 0; j < n; j++) {
                NvDescTypedItem it;
                it.flag = 0;
                it.value = 0;
                it.flag = p[k + j] >> 5 & 1;
                it.value = p[k + j] & 31;
                e.items.push_back(it);
            }
        }
        k += n;
        i->push_back(e);
    }
    return 0;
}

int CNvDescriptorParser::OnTypedList(CNvDescriptor *const d)
{
    std::vector<NvDescTypedEntry> info;
    int r = ParseTypedList(d, &info);

    if (listener)
        listener->OnTypedList(&info);
    return r;
}

__asm__(".set _ZNSt6vectorI15NvDescTypedItemSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c1820\n"
        ".set _ZNSt6vectorI16NvDescTypedEntrySaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_, FUN_081c6120\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK15NvDescTypedItemSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c60e0\n"
        ".global FUN_081b3d20\n"
        ".set FUN_081b3d20, _ZN19CNvDescriptorParser14ParseTypedListEP13CNvDescriptorPSt6vectorI16NvDescTypedEntrySaIS3_EE");
