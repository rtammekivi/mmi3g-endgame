/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return -linkonce=_ZN9CDemuxAsf13OnStreamPropsILi0EEEiP16NvAsfStreamProps=FUN_080fed00 -lsda=FUN_080fed00=d_0837c06b -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 _ZdaPv=0x08045984 _Znaj=0x08044fdc memcpy=0x0804524c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include <string.h>
#include <map>
#include <list>

struct NvGuid {
    unsigned char b[16];
    bool operator==(const NvGuid &o) const __asm__("FUN_08117200");
};

struct NvVReq {
    int x[0x440 / 4];
    unsigned fourcc;
    int x444;
    unsigned width;
    unsigned height;
    int x450[4];
    unsigned char *extra;
    unsigned extra_len;
};

enum NvAudioCodec {
    NV_AUDIO_MP3 = 1,
    NV_AUDIO_WMA = 2,
    NV_AUDIO_AC3 = 28,
    NV_AUDIO_MPEG = 29,
    NV_AUDIO_PCM = 31
};

struct CMediaAudioConf {
    NvAudioCodec codec;
    int x4;
    unsigned bitrate;
    unsigned channels;
    unsigned rate;
    unsigned bits;
    unsigned tag;
    unsigned align;
    unsigned channel_mask;
    unsigned options;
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
    NvByteArray &operator=(unsigned char *q)
    {
        if (q != p) {
            if (p)
                delete[] p;
            p = q;
        }
        return *this;
    }
    operator unsigned char *() const { return p; }
};

struct NvAvItem {
    int d[5];
};

struct NvAvConf {
    int encrypted;
    int x4;
    NvGuid type;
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


extern const NvGuid g_asf_audio_media __asm__("d_082b20e4");
extern const NvGuid g_asf_video_media __asm__("d_082b20f4");

struct NvWaveFormat {
    unsigned short tag;
    unsigned short channels;
    unsigned rate;
    unsigned bytes_per_sec;
    unsigned short align;
    unsigned short bits;
    unsigned short extra_len;
    unsigned char *extra;
    bool Wma1(struct NvWma1 *x) const __asm__("FUN_08119a20");
    bool Wma2(struct NvWma2 *x) const __asm__("FUN_08119aa0");
};

struct NvWma1 {
    unsigned short samples_per_block;
    unsigned short options;
};

struct NvWma2 {
    unsigned samples_per_block;
    unsigned short options;
    unsigned super_block_align;
};

struct NvWmaProExtra {
    unsigned short bits;
    unsigned channel_mask;
    unsigned x8;
    unsigned x12;
    unsigned short flags;
    unsigned short x18;
};

bool NvParseWmaProExtra(const NvWaveFormat *wf, NvWmaProExtra *e) __asm__("FUN_08119b40");

struct NvBitmapInfo {
    unsigned width;
    unsigned height;
    unsigned char flags;
    unsigned short format_size;
    const unsigned char *x12;
    unsigned size;
    unsigned bi_width;
    unsigned bi_height;
    unsigned short planes;
    unsigned short bit_count;
    unsigned compression;
    unsigned image_size;
    unsigned x40;
    unsigned x44;
    unsigned x48;
    unsigned x52;
    const unsigned char *extra;
};

struct NvAsfStreamProps {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
    NvGuid type;
    NvGuid ecc;
    unsigned long long time_offset;
    unsigned tsd_len;
    unsigned ecc_len;
    unsigned stream : 7;
    unsigned reserved : 8;
    unsigned encrypted : 1;
    bool AudioFormat(NvWaveFormat *w) const __asm__("FUN_081198c0");
    bool VideoFormat(NvBitmapInfo *v) const __asm__("FUN_08119d40");
};

struct INvVBase {
    virtual void v0();
};

struct CDemuxAsf : virtual INvVBase {
    char pad4[0x31c - 4];
    NvAvMap m_map;
    char pad328[0x340 - 0x31c - sizeof(NvAvMap)];
    unsigned m_video_id;
    unsigned m_audio_id;
    template <int N> int OnStreamProps(NvAsfStreamProps *o);
};

template NvAvTree::iterator NvAvTree::lower_bound(const unsigned &);

template <int N> int CDemuxAsf::OnStreamProps(NvAsfStreamProps *o)
{
    unsigned id = o->stream;
    NvAvConf &c = m_map[id];
    c.type = o->type;
    c.encrypted = o->encrypted;
    if (o->type == g_asf_audio_media) {
        NvWaveFormat wf;
        if (!o->AudioFormat(&wf))
            return 0;
        switch (wf.tag) {
        case 0x55:
            c.audio.codec = NV_AUDIO_MP3;
            break;
        case 1:
            c.audio.codec = NV_AUDIO_PCM;
            break;
        case 0x50:
            c.audio.codec = NV_AUDIO_MPEG;
            break;
        case 0x160:
        case 0x161:
        case 0x162:
        case 0x163:
            c.audio.codec = NV_AUDIO_WMA;
            break;
        case 0x2000:
            c.audio.codec = NV_AUDIO_AC3;
            break;
        default:
            return 0x80000018;
        }
        c.audio.bitrate = wf.bytes_per_sec * 8;
        c.audio.bits = wf.bits;
        c.audio.channels = wf.channels;
        c.audio.rate = wf.rate;
        c.audio.tag = wf.tag;
        c.audio.align = wf.align;
        c.audio.channel_mask = (1 << wf.channels) - 1;
        NvWma1 w1;
        NvWma2 w2;
        NvWmaProExtra pe;
        if (wf.Wma1(&w1))
            c.audio.options = w1.options;
        else if (wf.Wma2(&w2))
            c.audio.options = w2.options;
        else if (NvParseWmaProExtra(&wf, &pe)) {
            c.audio.bits = pe.bits;
            c.audio.channel_mask = pe.channel_mask;
            c.audio.options = pe.flags;
        }
        if (!m_audio_id)
            m_audio_id = o->stream;
    } else if (o->type == g_asf_video_media) {
        NvBitmapInfo v;
        if (!o->VideoFormat(&v))
            return 0;
        c.video.fourcc = v.compression;
        c.video.extra_len = v.size - 40;
        if (c.video.extra_len) {
            c.data = new unsigned char[c.video.extra_len];
            memcpy(c.data, v.extra, c.video.extra_len);
            c.video.extra = c.data;
        } else
            c.video.extra = 0;
        c.video.width = v.bi_width;
        c.video.height = v.bi_height;
        if (!m_video_id)
            m_video_id = o->stream;
    }
    return 0;
}

template int CDemuxAsf::OnStreamProps<0>(NvAsfStreamProps *);
