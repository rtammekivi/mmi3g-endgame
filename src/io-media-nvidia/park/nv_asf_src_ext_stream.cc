/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf11OnExtStreamILi0EEEiP14NvAsfExtStream=FUN_080ffbc0 -lsda=FUN_080ffbc0=d_0837c08b -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 memcpy=0x0804524c _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <map>
#include <list>
#include <string.h>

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

struct NvGuid {
    unsigned char b[16];
};

struct NvAvItem {
    NvGuid id;
    unsigned short size;
    NvAvItem() {}
    NvAvItem(const NvGuid &g, unsigned short s)
    {
        memcpy(id.b, g.b, 16);
        size = s;
        __asm__ ("" : "+r" (size));
        __asm__ ("" : "+r" (size));
        __asm__ ("" : "+r" (size));
    }
    NvAvItem(const unsigned char *g, unsigned short s)
    {
        memcpy(id.b, g, 16);
        size = s;
    }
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
        ".set _ZNSt4listI8NvAvItemSaIS0_EE6insertESt14_List_iteratorIS0_RS0_PS0_ERKS0_, FUN_08103900\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE11lower_boundERS1_, FUN_08103d00\n"
        ".set _ZNSt8_Rb_treeIjSt4pairIKj8NvAvConfESt10_Select1stIS3_ESt4lessIjESaIS3_EE13insert_uniqueESt17_Rb_tree_iteratorIS3_RS3_PS3_ERKS3_, FUN_081037e0");
extern template void std::_List_base<NvAvItem, std::allocator<NvAvItem> >::__clear();
extern template std::list<NvAvItem>::iterator std::list<NvAvItem>::insert(std::list<NvAvItem>::iterator, const NvAvItem &);
extern template NvAvTree::iterator NvAvTree::insert_unique(NvAvTree::iterator, const NvAvMap::value_type &);


struct NvAsfPayloadExt {
    NvGuid id;
    unsigned short size;
    unsigned info_len;
    unsigned char *info;
};

struct NvAsfStreamProps {
    char pad0[4];
};

struct NvAsfExtStream {
    char pad0[84];
    unsigned short stream;
    unsigned short lang;
    long long avg_time;
    unsigned short name_count;
    unsigned short ext_count;
    void *names;
    NvAsfPayloadExt *exts;
    int has_props;
    NvAsfStreamProps props;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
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
    virtual int OnStreamProps(NvAsfStreamProps *p);
    char pad4[0x31c - 4];
    NvAvMap m_map;
    template <int N> int OnExtStream(NvAsfExtStream *o);
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

static inline NvAvItem MakeItem(const NvAsfPayloadExt &e)
{
    NvAvItem it;
    memcpy(it.id.b, e.id.b, 16);
    it.size = e.size;
    return it;
}

static inline NvAvItem MakeItem2(const NvAsfPayloadExt *e)
{
    NvAvItem it;
    memcpy(it.id.b, e->id.b, 16);
    it.size = e->size;
    return it;
}

template <int N> int CDemuxAsf::OnExtStream(NvAsfExtStream *o)
{
    NvAvConf &c = m_map[o->stream];
    c.list.clear();
    for (unsigned i = 0; i < o->ext_count; i++) {
        NvAvItem it;
        it = NvAvItem(o->exts[i].id, o->exts[i].size);
        c.list.push_back(it);
    }
    if (o->has_props) {
        int r = OnStreamProps(&o->props);
        if (__builtin_expect(r < 0, 1))
            return r;
    }
    return 0;
}

template int CDemuxAsf::OnExtStream<0>(NvAsfExtStream *);
