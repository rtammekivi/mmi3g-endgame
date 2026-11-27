/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 __cxa_begin_catch=0x08045bb8 __cxa_rethrow=0x0804500c __cxa_end_catch=0x08045480 memcpy=0x0804524c */
#include <vector>

struct NvDescUcItem {
    unsigned a;
    unsigned b;
    unsigned c;
};

class CNvDescriptor {
public:
    CNvDescriptor &operator=(const CNvDescriptor &o);
    CNvDescriptor(const CNvDescriptor &o);
    virtual ~CNvDescriptor();

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

extern template __gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> >, __gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> > >(__gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> >, __gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> >, __gnu_cxx::__normal_iterator<CNvDescriptor *, std::vector<CNvDescriptor> >, __false_type);

struct NvDescLang {
    unsigned code;
    unsigned type;
    char lang[4];
};

struct NvDescIaSvc {
    unsigned id;
    unsigned type;
};

struct NvDescIaB {
    unsigned a;
    unsigned b;
};

struct NvDescIaRegion {
    unsigned char cc[4];
    unsigned a;
    unsigned b;
    unsigned c;
};

struct NvDescIaNvod {
    unsigned ts_id;
    unsigned onid;
    unsigned service_id;
};

struct NvDescIaContent {
    unsigned char n1;
    unsigned char n2;
    unsigned char u1;
    unsigned char u2;
};

struct NvDescIaRating {
    unsigned country;
    unsigned rating;
};

struct NvDescIa28 {
    unsigned v[7];
};

struct NvDescIaSub {
    unsigned char lang[4];
    unsigned type;
    unsigned comp_page;
    unsigned anc_page;
};

struct NvDescIa20 {
    unsigned v[5];
};

struct NvDescIa8 {
    unsigned a;
    unsigned b;
};

struct NvDescIa24 {
    unsigned v[6];
};

extern template __gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> >, __gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> > >(__gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> >, __gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> >, __gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> >, __gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> > >(__gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> >, __gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> >, __gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> >, __gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> > >(__gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> >, __gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> >, __gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> >, __gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> > >(__gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> >, __gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> >, __gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> >, __gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> > >(__gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> >, __gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> >, __gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> >, __gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> > >(__gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> >, __gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> >, __gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> >, __gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> > >(__gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> >, __gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> >, __gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> >, __gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> > >(__gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> >, __gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> >, __gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> >, __gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> > >(__gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> >, __gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> >, __gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> >, __gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> > >(__gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> >, __gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> >, __gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> >, __gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> > >(__gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> >, __gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> >, __gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> >, __false_type);
extern template __gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> >, __gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> > >(__gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> >, __gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> >, __gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> >, __false_type);

template void std::vector<unsigned char>::_M_insert_aux(std::vector<unsigned char>::iterator, const unsigned char &);
template void std::vector<NvDescLang>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescLang *, std::vector<NvDescLang> >, const NvDescLang &);
template void std::vector<NvDescIaSvc>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaSvc *, std::vector<NvDescIaSvc> >, const NvDescIaSvc &);
template void std::vector<NvDescIaB>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaB *, std::vector<NvDescIaB> >, const NvDescIaB &);
template void std::vector<NvDescIaRegion>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaRegion *, std::vector<NvDescIaRegion> >, const NvDescIaRegion &);
template void std::vector<NvDescIaNvod>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaNvod *, std::vector<NvDescIaNvod> >, const NvDescIaNvod &);
template void std::vector<NvDescIaContent>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaContent *, std::vector<NvDescIaContent> >, const NvDescIaContent &);
template void std::vector<NvDescIaRating>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaRating *, std::vector<NvDescIaRating> >, const NvDescIaRating &);
template void std::vector<char>::_M_insert_aux(std::vector<char>::iterator, const char &);
template void std::vector<NvDescIa28>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIa28 *, std::vector<NvDescIa28> >, const NvDescIa28 &);
template void std::vector<NvDescIaSub>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIaSub *, std::vector<NvDescIaSub> >, const NvDescIaSub &);
template void std::vector<NvDescIa20>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIa20 *, std::vector<NvDescIa20> >, const NvDescIa20 &);
template void std::vector<NvDescIa8>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIa8 *, std::vector<NvDescIa8> >, const NvDescIa8 &);
template void std::vector<NvDescIa24>::_M_insert_aux(__gnu_cxx::__normal_iterator<NvDescIa24 *, std::vector<NvDescIa24> >, const NvDescIa24 &);
template void std::vector<CNvDescriptor>::_M_insert_aux(std::vector<CNvDescriptor>::iterator, const CNvDescriptor &);
template NvDescUcItem *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<NvDescUcItem *, std::vector<NvDescUcItem> >, NvDescUcItem *>(__gnu_cxx::__normal_iterator<NvDescUcItem *, std::vector<NvDescUcItem> >, __gnu_cxx::__normal_iterator<NvDescUcItem *, std::vector<NvDescUcItem> >, NvDescUcItem *, __false_type);
template CNvDescriptor *std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, CNvDescriptor *>(__gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, __gnu_cxx::__normal_iterator<const CNvDescriptor *, std::vector<CNvDescriptor> >, CNvDescriptor *, __false_type);

__asm__(".global FUN_081c11c0\n"
        ".set FUN_081c11c0, _ZNSt6vectorIhSaIhEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPhS1_EERKh\n"
        ".global FUN_081c25e0\n"
        ".set FUN_081c25e0, _ZNSt6vectorIcSaIcEE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPcS1_EERKc\n"
        ".set _ZN13CNvDescriptorC1ERKS_, FUN_081139a0\n"
        ".set _ZN13CNvDescriptoraSERKS_, FUN_081138a0\n"
        ".set _ZN13CNvDescriptorD1Ev, FUN_08113b00\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP13CNvDescriptorSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081ca560\n"
        ".global FUN_081c3a60\n"
        ".set FUN_081c3a60, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP12NvDescUcItemSt6vectorIS2_SaIS2_EEEES3_ET0_T_S9_S8_12__false_type\n"
        ".global FUN_081c3aa0\n"
        ".set FUN_081c3aa0, _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK13CNvDescriptorSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type\n"
        ".global FUN_081c35a0\n"
        ".set FUN_081c35a0, _ZNSt6vectorI13CNvDescriptorSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10NvDescLangSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c6020\n"
        ".global FUN_081c12c0\n"
        ".set FUN_081c12c0, _ZNSt6vectorI10NvDescLangSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11NvDescIaSvcSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c6060\n"
        ".global FUN_081c15a0\n"
        ".set FUN_081c15a0, _ZNSt6vectorI11NvDescIaSvcSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9NvDescIaBSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c60a0\n"
        ".global FUN_081c1820\n"
        ".set FUN_081c1820, _ZNSt6vectorI9NvDescIaBSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP14NvDescIaRegionSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c6760\n"
        ".global FUN_081c1aa0\n"
        ".set FUN_081c1aa0, _ZNSt6vectorI14NvDescIaRegionSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP12NvDescIaNvodSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c67a0\n"
        ".global FUN_081c1d80\n"
        ".set FUN_081c1d80, _ZNSt6vectorI12NvDescIaNvodSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP15NvDescIaContentSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c7800\n"
        ".global FUN_081c2060\n"
        ".set FUN_081c2060, _ZNSt6vectorI15NvDescIaContentSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP14NvDescIaRatingSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c7880\n"
        ".global FUN_081c2360\n"
        ".set FUN_081c2360, _ZNSt6vectorI14NvDescIaRatingSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10NvDescIa28St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c78c0\n"
        ".global FUN_081c26e0\n"
        ".set FUN_081c26e0, _ZNSt6vectorI10NvDescIa28SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11NvDescIaSubSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c7920\n"
        ".global FUN_081c2a20\n"
        ".set FUN_081c2a20, _ZNSt6vectorI11NvDescIaSubSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10NvDescIa20St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c9060\n"
        ".global FUN_081c2d00\n"
        ".set FUN_081c2d00, _ZNSt6vectorI10NvDescIa20SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP9NvDescIa8St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c9800\n"
        ".global FUN_081c3000\n"
        ".set FUN_081c3000, _ZNSt6vectorI9NvDescIa8SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10NvDescIa24St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081c9ee0\n"
        ".global FUN_081c3280\n"
        ".set FUN_081c3280, _ZNSt6vectorI10NvDescIa24SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
struct NvDescIaEs {
    unsigned a;
    unsigned b;
    std::vector<CNvDescriptor> descs;
};

struct NvDescIaEs2 {
    unsigned a;
    unsigned b;
    std::vector<CNvDescriptor> descs;
};

struct NvDescIaSvc5 {
    unsigned a;
    unsigned b;
    unsigned c;
    unsigned d;
    unsigned e;
    std::vector<CNvDescriptor> descs;
};

#define FT_IA_IT(T) __gnu_cxx::__normal_iterator<T *, std::vector<T> >
#define FT_IA_UC(T) extern template FT_IA_IT(T) std::__uninitialized_copy_aux<FT_IA_IT(T), FT_IA_IT(T) >(FT_IA_IT(T), FT_IA_IT(T), FT_IA_IT(T), __false_type)

extern template std::vector<CNvDescriptor> &std::vector<CNvDescriptor>::operator=(const std::vector<CNvDescriptor> &);
FT_IA_UC(NvDescIaEs);
FT_IA_UC(NvDescIaEs2);
FT_IA_UC(NvDescIaSvc5);

template void std::vector<NvDescIaEs>::_M_insert_aux(std::vector<NvDescIaEs>::iterator, const NvDescIaEs &);
template void std::vector<NvDescIaEs2>::_M_insert_aux(std::vector<NvDescIaEs2>::iterator, const NvDescIaEs2 &);
template void std::vector<NvDescIaSvc5>::_M_insert_aux(std::vector<NvDescIaSvc5>::iterator, const NvDescIaSvc5 &);

__asm__(".set _ZNSt6vectorI13CNvDescriptorSaIS0_EEaSERKS2_, FUN_081ccb20\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP10NvDescIaEsSt6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081ca700\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP11NvDescIaEs2St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081caa40\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIP12NvDescIaSvc5St6vectorIS2_SaIS2_EEEES7_ET0_T_S9_S8_12__false_type, FUN_081cad80\n"
        ".global FUN_081c3c40\n"
        ".set FUN_081c3c40, _ZNSt6vectorI10NvDescIaEsSaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_081c4520\n"
        ".set FUN_081c4520, _ZNSt6vectorI11NvDescIaEs2SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_\n"
        ".global FUN_081c4e00\n"
        ".set FUN_081c4e00, _ZNSt6vectorI12NvDescIaSvc5SaIS0_EE13_M_insert_auxEN9__gnu_cxx17__normal_iteratorIPS0_S2_EERKS0_");
