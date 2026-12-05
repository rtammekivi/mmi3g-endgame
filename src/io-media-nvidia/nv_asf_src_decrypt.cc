/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf7DecryptILi0EEEiP8NvAsfPktPh=FUN_08101c60 -lsda=FUN_08101c60=d_0837c0c7 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>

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

struct NvGuid {
    unsigned char b[16];
    bool operator==(const NvGuid &o) const __asm__("FUN_08117200");
};

struct NvAvItem {
    NvGuid guid;
    unsigned short size;
    unsigned short x12;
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
    unsigned char ctr[16];
    unsigned char ks[16];
    unsigned long long block;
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

extern const NvGuid nv_asf_guid_iv __asm__("s_082b2284");

struct fn_aes {
    unsigned encrypt(const unsigned char *in, unsigned char *out, unsigned len) __asm__("FUN_08185c60");
};

struct NvAsfStream {
    char pad0[12];
    unsigned char id;
    char pad13[11];
    unsigned off;
    char pad28[4];
    const unsigned char *ext;
};

struct NvAsfPkt {
    NvAsfStream *st;
    int info[2];
    unsigned len;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x31c - 4];
    NvAvMap m_map;
    char pad328[0x36c - 0x328];
    fn_aes m_aes;
    void put_be64(unsigned char *p, unsigned long long v) throw() __asm__("FUN_08102440");
    template <int N> int Decrypt(NvAsfPkt *p, unsigned char *d);
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> int CDemuxAsf::Decrypt(NvAsfPkt *p, unsigned char *d)
{
    NvAvConf &c = m_map[p->st->id];
    if (!c.x0 || !c.x4)
        return 0;
    const unsigned char *ext = p->st->ext;
    unsigned len = 0;
    for (std::list<NvAvItem>::const_iterator it = c.list.begin(); it != c.list.end(); ++it) {
            if (it->size == 0xffff) {
                len = ext[0] | ext[1] << 8;
                ext += 2;
            } else
                len = it->size;
            if (it->guid == nv_asf_guid_iv)
                break;
            ext += len;
        }
    unsigned n = p->len;
    unsigned off = p->st->off;
    if (off == 0) {
        unsigned long long iv = 0;
        for (unsigned i = 0; i < len; i++) {
            iv = iv << 8;
            iv = iv | ext[i];
        }
        put_be64(c.ctr, iv);
        c.block = 0;
    } else if (off & 15) {
        unsigned k = 16 - (off & 15);
        if (k > n)
            k = n;
        for (unsigned i = 0; i < k; i++)
            *d++ ^= c.ks[(off & 15) + i];
        n -= k;
    }
    while (n) {
        put_be64(c.ctr + 8, c.block);
        c.block++;
        unsigned r = m_aes.encrypt(c.ctr, c.ks, 16);
        if (r >> 31)
            return r;
        unsigned k = n;
        if (k > 16)
            k = 16;
        for (unsigned i = 0; i < k; i++)
            *d++ ^= c.ks[i];
        n -= k;
    }
    return 0;
}

template int CDemuxAsf::Decrypt<0>(NvAsfPkt *, unsigned char *);
