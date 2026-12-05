/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf5ParseILi0EEEiv=FUN_080fbea0 -lsda=FUN_080fbea0=d_0837c017 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __movstr_i4_even=0x0804506c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvVReq {
    int x[0x468 / 4];
};

struct CMediaAudioConf {
    short x[47];
};

struct NvByteArray {
    unsigned char *p;
    ~NvByteArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

struct NvAvItem {
    int d[5];
};

struct NvAvConf {
    int x0;
    int x4;
    int x8[4];
    NvVReq video;
    CMediaAudioConf audio;
    NvByteArray data;
    int size;
    int used;
    int pos;
    std::list<NvAvItem> list;
    char pad[0x51c - 0x4f4];
    NvAvConf();
    NvAvConf(const NvAvConf &);
};

typedef std::map<unsigned, NvAvConf> NvAvMap;
typedef std::_Rb_tree<unsigned, NvAvMap::value_type, std::_Select1st<NvAvMap::value_type>, std::less<unsigned>, std::allocator<NvAvMap::value_type> > NvAvTree;

__asm__(".set _ZN8NvAvConfC1Ev, FUN_08101b20\n"
        ".set _ZN8NvAvConfC1ERKS_, FUN_08103a80\n"
        ".set _ZNSt10_List_baseI8NvAvItemSaIS0_EE7__clearEv, FUN_081037a0\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE11lower_boundERS1_, FUN_08103d00\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE8_M_eraseEPSt13_Rb_tree_nodeIS3_E, FUN_08103620\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE13insert_uniqueESt17_Rb_tree_iteratorIS3_RS3_PS3_ERKS3_, FUN_081037e0");
extern template void std::_List_base<NvAvItem, std::allocator<NvAvItem> >::__clear();
extern template NvAvTree::iterator NvAvTree::insert_unique(NvAvTree::iterator, const NvAvMap::value_type &);
extern template void NvAvTree::_M_erase(NvAvTree::_Link_type);

struct CNvAsfParser {
    int Start() __asm__("FUN_08117860");
    int SetCallback(void *f, void *ctx) __asm__("FUN_081176a0");
    int Process() __asm__("FUN_08117580");
    int Seek(unsigned long long pos) __asm__("FUN_081176c0");
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x8c];
    CNvAsfParser m_parser;
    char pad94[0x27c - 0x91];
    void *m_cb;
    void *m_ctx;
    char pad284[0x2a0 - 0x284];
    int m_done;
    char pad2a4[0x31c - 0x2a4];
    NvAvMap m_map;
    int m_x328[6];
    unsigned m_video;
    unsigned m_audio;
    int m_x348;
    int m_x34c;
    int m_x350;
    unsigned long long m_x354;
    unsigned long long m_x35c;
    unsigned long long m_x364;
    char pad36c[0x574 - 0x36c];
    int m_x574;
    char pad578[0x588 - 0x578];
    int m_x588;
    template <int N> int Parse();
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> int CDemuxAsf::Parse()
{
    int r = m_parser.Start();
    if (__builtin_expect(NV_FAILED(r), 1))
        return r;
    r = m_parser.SetCallback(m_cb, m_ctx);
    if (NV_FAILED(r))
        return r;
    m_video = 0;
    m_audio = 0;
    m_map.clear();
    m_x348 = 1;
    m_x34c = 1;
    m_x588 = 0;
    m_x574 = 0;
    m_x354 = 0;
    m_x35c = 0;
    m_x364 = 0;
    m_done = 0;
    do {
        r = m_parser.Process();
        if (NV_FAILED(r))
            return r;
    } while (!m_done);
    if (m_video && m_map[m_video].x0 && __builtin_expect(!m_map[m_video].x4, 0))
        return 0x80000022;
    if (m_audio && m_map[m_audio].x0 && __builtin_expect(!m_map[m_audio].x4, 0))
        return 0x80000022;
    if (m_x364) {
        r = m_parser.Seek(m_x364);
        if (NV_FAILED(r))
            return r;
        r = m_parser.Process();
        if (NV_FAILED(r) && r != (int)0x8000001c)
            return r;
        r = m_parser.Seek(m_x35c);
        if (NV_FAILED(r))
            return r;
    }
    return 0;
}

template int CDemuxAsf::Parse<0>();
