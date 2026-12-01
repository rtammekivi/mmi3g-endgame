/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include -linkonce= -nopad */
/* asmtree-syms: _Znwj=0x08044fa0 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
struct NvVReq {
    char x[0x468];
    NvVReq();
};

struct CMediaAudioConf {
    char x[0x60];
    CMediaAudioConf();
};

struct NvByteArray {
    unsigned char *p;
    NvByteArray() : p(0) {}
    ~NvByteArray()
    {
        if (p)
            delete[] p;
        p = 0;
    }
};

#include <list>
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
    NvAvConf();
};

__asm__(".set _ZN6NvVReqC1Ev, FUN_080de5a0\n"
        ".set _ZN15CMediaAudioConfC1Ev, FUN_080e0280\n"
        ".global FUN_081019e0\n.set FUN_081019e0, _ZN8NvAvConfC2Ev\n"
        ".global FUN_08101b20\n.set FUN_08101b20, _ZN8NvAvConfC1Ev");

NvAvConf::NvAvConf() : x0(0), x4(0), size(0), used(0), pos(0)
{
}
