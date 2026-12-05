/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf14OnStreamGroupsILi0EEEiP17NvAsfStreamGroups=FUN_08100920 -lsda=FUN_08100920=d_0837c0ab -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>

struct NvVReq {
    int x[0x468 / 4];
};

struct CMediaAudioConf {
    short x[20];
    int peak_ref;
    int avg_ref;
    int peak_target;
    int avg_target;
    short y[19];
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
    int aspect_x;
    int aspect_y;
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


struct NvGuid {
    unsigned char b[16];
    bool operator!=(const NvGuid &o) const __asm__("FUN_08117220");
};

extern const NvGuid g_asf_group_guid __asm__("d_082b21a4");

struct NvAsfGroupEntry {
    unsigned short type;
    unsigned short len;
    unsigned char *data;
};

struct NvAsfStreamGroup {
    NvGuid id;
    unsigned x10;
    unsigned short count;
    NvAsfGroupEntry *entries;
    unsigned x1c;
    unsigned x20;
};

struct NvAsfStreamGroups {
    char pad0[36];
    unsigned short count;
    NvAsfStreamGroup *groups;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x31c - 4];
    NvAvMap m_map;
    char pad[0x574 - 0x31c - sizeof(NvAvMap)];
    int m_all;
    template <int N> int OnStreamGroups(NvAsfStreamGroups *o);
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> int CDemuxAsf::OnStreamGroups(NvAsfStreamGroups *o)
{
    for (unsigned i = 0; i < o->count; i++) {
        if (o->groups[i].id != g_asf_group_guid)
            continue;
        for (unsigned j = 0; j < o->groups[i].count; j++) {
            if (o->groups[i].entries[j].type != 1)
                continue;
            for (unsigned k = 0; k < o->groups[i].entries[j].len / 2u; k++) {
                unsigned char *d = o->groups[i].entries[j].data;
                unsigned id = d[k * 2] | d[k * 2 + 1] << 8;
                if (id == 0)
                    m_all = 1;
                else
                    m_map[id].x4 = 1;
            }
        }
    }
    return 0;
}

template int CDemuxAsf::OnStreamGroups<0>(NvAsfStreamGroups *);
