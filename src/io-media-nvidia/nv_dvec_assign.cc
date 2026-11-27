/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: memmove=0x080450d8 _ZNSt24__default_alloc_templateILb1ELi0EE8allocateEj=0x08044fa0 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
#include <vector>

class dvas_desc {
public:
    virtual ~dvas_desc();
    dvas_desc &operator=(const dvas_desc &o) __asm__("FUN_081138a0");

private:
    unsigned char m_data[0x100];
    unsigned m_len;
};

struct dvas_e8a {
    unsigned a, b;
};

struct dvas_e20 {
    unsigned a, b, c, d, e;
};

struct dvas_e8b {
    unsigned a, b;
};

typedef std::vector<unsigned char> dvas_vu8;
typedef std::vector<dvas_desc> dvas_vdesc;
typedef std::vector<dvas_e8a> dvas_v8a;
typedef std::vector<dvas_e20> dvas_v20;
typedef std::vector<dvas_e8b> dvas_v8b;

template<> dvas_desc *std::__uninitialized_copy_aux<dvas_vdesc::const_iterator, dvas_desc *>(dvas_vdesc::const_iterator, dvas_vdesc::const_iterator, dvas_desc *, __false_type);
template<> dvas_e8a *std::__uninitialized_copy_aux<dvas_v8a::const_iterator, dvas_e8a *>(dvas_v8a::const_iterator, dvas_v8a::const_iterator, dvas_e8a *, __false_type);
template<> dvas_e20 *std::__uninitialized_copy_aux<dvas_v20::const_iterator, dvas_e20 *>(dvas_v20::const_iterator, dvas_v20::const_iterator, dvas_e20 *, __false_type);
template<> dvas_e8b *std::__uninitialized_copy_aux<dvas_v8b::const_iterator, dvas_e8b *>(dvas_v8b::const_iterator, dvas_v8b::const_iterator, dvas_e8b *, __false_type);
template<> template<> dvas_desc *dvas_vdesc::_M_allocate_and_copy(size_type, const_iterator, const_iterator);
template<> template<> dvas_e8a *dvas_v8a::_M_allocate_and_copy(size_type, const_iterator, const_iterator);
template<> template<> dvas_e20 *dvas_v20::_M_allocate_and_copy(size_type, const_iterator, const_iterator);
template<> template<> dvas_e8b *dvas_v8b::_M_allocate_and_copy(size_type, const_iterator, const_iterator);

const unsigned char *dvas_pes_payload(const unsigned char *p, int *len) __asm__("FUN_081cc960");
const unsigned char *dvas_pes_payload(const unsigned char *p, int *len)
{
    if (p[0] == 0 && p[1] == 0 && p[2] == 1) {
        int hl;

        switch (p[3]) {
        case 0xbc:
        case 0xbe:
        case 0xbf:
        case 0xf0:
        case 0xf1:
        case 0xf2:
        case 0xf8:
        case 0xff:
            hl = 6;
            break;
        default:
            hl = 9 + p[8];
            break;
        }
        *len -= hl;
        return p + hl;
    }
    return p;
}

template dvas_vu8 &dvas_vu8::operator=(const dvas_vu8 &);
template dvas_vdesc &dvas_vdesc::operator=(const dvas_vdesc &);
template dvas_v8a &dvas_v8a::operator=(const dvas_v8a &);
template dvas_v20 &dvas_v20::operator=(const dvas_v20 &);
template dvas_v8b &dvas_v8b::operator=(const dvas_v8b &);

__asm__(".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK9dvas_descSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c3aa0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvas_e8aSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c60e0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvas_e20St6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c90c0\n"
        ".set _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPK8dvas_e8bSt6vectorIS2_SaIS2_EEEEPS2_ET0_T_SB_SA_12__false_type, FUN_081c9840\n"
        ".set _ZNSt6vectorI9dvas_descSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_081cd160\n"
        ".set _ZNSt6vectorI8dvas_e8aSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_081cd2a0\n"
        ".set _ZNSt6vectorI8dvas_e20SaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_081cd300\n"
        ".set _ZNSt6vectorI8dvas_e8bSaIS0_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS0_S2_EEEEPS0_jT_SA_, FUN_081cd360\n"
        ".global FUN_081cca40\n.set FUN_081cca40, _ZNSt6vectorIhSaIhEEaSERKS1_\n"
        ".global FUN_081ccb20\n.set FUN_081ccb20, _ZNSt6vectorI9dvas_descSaIS0_EEaSERKS2_\n"
        ".global FUN_081ccd00\n.set FUN_081ccd00, _ZNSt6vectorI8dvas_e8aSaIS0_EEaSERKS2_\n"
        ".global FUN_081cce40\n.set FUN_081cce40, _ZNSt6vectorI8dvas_e20SaIS0_EEaSERKS2_\n"
        ".global FUN_081ccfc0\n.set FUN_081ccfc0, _ZNSt6vectorI8dvas_e8bSaIS0_EEaSERKS2_\n"
        ".global FUN_081cd100\n.set FUN_081cd100, _ZNSt6vectorIhSaIhEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKhS1_EEEEPhjT_S9_");
