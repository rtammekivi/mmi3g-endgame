/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf6OnDataILi0EEEiP12NvAsfDataObj=FUN_08100f60 -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 __fpscr_values=0x0837a6b4 */
#include <map>
#include <list>

struct NvVReq {
    char pad0[0x448];
    unsigned width;
    unsigned height;
    float aspect;
    char pad454[0x468 - 0x454];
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

struct NvGuid {
    unsigned char b[16];
    bool operator==(const NvGuid &o) const __asm__("FUN_08117200");
};

extern const NvGuid g_asf_video_guid __asm__("d_082b20f4");

struct NvAvConf {
    int x0;
    int x4;
    NvGuid type;
    NvVReq video;
    CMediaAudioConf audio;
    NvByteArray data;
    unsigned aspect_x;
    unsigned aspect_y;
    unsigned pos;
    std::list<NvAvItem> list;
    char pad[0x51c - 0x4f4];
    NvAvConf();
    NvAvConf(const NvAvConf &);
};

typedef std::map<unsigned, NvAvConf> NvAvMap;

__asm__(".set _ZNSt22_Rb_tree_base_iterator12_M_incrementEv, FUN_08103a00");

struct NvAsfDataObj {
    unsigned char guid[16];
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    unsigned char file_id[16];
    unsigned long long packets;
    char pad3c[4];
    unsigned long long first;
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x2a0 - 4];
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
    int m_all;
    template <int N> int OnData(NvAsfDataObj *p);
};

template <int N> int CDemuxAsf::OnData(NvAsfDataObj *p)
{
    m_x354 = p->pos;
    m_x35c = p->first;
    if (p->size && p->packets)
        m_x364 = m_x354 + p->size;
    unsigned max = 0;
    for (NvAvMap::iterator it = m_map.begin(); it != m_map.end(); ++it) {
        if (m_all)
            it->second.x4 = 1;
        if (it->second.aspect_x && it->second.aspect_y)
            it->second.video.aspect = ((float)it->second.video.width / (float)it->second.aspect_x) /
                ((float)it->second.video.height / (float)it->second.aspect_y);
        else
            it->second.video.aspect = (float)it->second.video.width / (float)it->second.video.height;
        if (it->second.type == g_asf_video_guid && it->second.pos > max)
            m_video = it->first;
    }
    m_done = 1;
    return 3;
}

template int CDemuxAsf::OnData<0>(NvAsfDataObj *);
