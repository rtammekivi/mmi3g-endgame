/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf8SetSpeedILi0EEEifx=FUN_080fd680 -lsda=FUN_080fd680=d_0837c04b -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixsfdi=0x08045804 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __movstr_i4_even=0x0804506c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>

static inline bool NV_FAILED(int r) { return r < 0; }

struct NvVReq {
    int x[0x468 / 4];
};

struct CMediaAudioConf {
    int x0;
    int x4;
    int x8;
    short x[41];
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
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE13insert_uniqueESt17_Rb_tree_iteratorIS3_RS3_PS3_ERKS3_, FUN_081037e0");
extern template void std::_List_base<NvAvItem, std::allocator<NvAvItem> >::__clear();
extern template NvAvTree::iterator NvAvTree::insert_unique(NvAvTree::iterator, const NvAvMap::value_type &);

struct NvAsfTrick {
    void *cb;
    void *ctx;
    long long step;
    unsigned skip;
    long long pos;
    int x28;
    int mode;
    int done;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x44];
    float m_speed;
    char pad4c[0x27c - 0x4c];
    NvAsfTrick m_trick;
    char pad2a4[0x31c - 0x2a4];
    NvAvMap m_map;
    long long m_x328;
    long long m_x330;
    int m_x338[2];
    unsigned m_video;
    unsigned m_audio;
    int m_x348;
    int m_x34c;
    int m_x350;
    char pad354[0x588 - 0x354];
    int m_x588;
    template <int N> int SetSpeed(float speed, long long pos);
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> int CDemuxAsf::SetSpeed(float speed, long long pos)
{
    if (speed != 1.0 && speed != 0.0 && !(m_x350 && (m_x588 || (m_x330 && m_x328))))
        return 0x8000000a;
    m_trick.pos = pos;
    m_speed = speed;
    if (m_video) {
        m_trick.mode = speed < 0.0 || speed > 8.0;
        m_trick.step = (long long)((__builtin_expect(m_speed < 0.0, 0) ? -m_speed : m_speed) * 90000.0f);
    } else {
        if (!m_audio)
            return 0x8000000a;
        m_trick.mode = speed < 0.0 || speed > 8.0;
        m_trick.step = 0;
        if (!m_map[m_audio].audio.x8)
            goto fail;
    }
    m_trick.skip = (unsigned)((m_speed < 0.0 ? -m_speed : m_speed) + 0.99);
    return 0;
fail:
    return 0x8000000a;
}

template int CDemuxAsf::SetSpeed<0>(float, long long);
