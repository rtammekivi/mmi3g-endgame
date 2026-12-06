/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
#include <vector>

struct cdx_track {
    int x0;
    int x4;
    int x8;
    int flags;
};

typedef std::vector<cdx_track> cdx_tracks;

struct cdx_unk {
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual int SetNormal(bool normal);
};

struct cdx_play {
    unsigned start;
    unsigned end;
    unsigned skip;
    unsigned step;
    unsigned mult_cur;
    unsigned mult;
};

struct cdx_demux {
    virtual void v0();
    char pad[0x48 - 4];
    float speed;
    char pad2[0xe8 - 0x4c];
    cdx_tracks tracks;
    cdx_unk *xf4;
    char pad3[0x13c - 0xf8];
    cdx_play play;
    int set_speed(float s) __asm__("FUN_081a3d20");
};

int cdx_demux::set_speed(float s)
{
    speed = s;
    cdx_unk *p = xf4;
    if (p) {
        int r = p->SetNormal(s == 1.0);
        if (r < 0)
            return r;
    }
    if (speed == 1.0) {
        play.step = 0;
        play.skip = 0;
        play.mult = 1;
        play.mult_cur = 1;
        return 0;
    }
    if (speed == 0.0) {
        play.step = 0;
        play.skip = 0;
        play.mult = 0;
        play.mult_cur = 0;
        return 0;
    }
    cdx_play *pl = &play;
    pl->mult = 22;
    if (speed > 0.0)
        pl->step = pl->mult * ((unsigned)(speed + 0.99) - 1);
    else if (speed < 0.0)
        pl->step = pl->mult * ((unsigned)(-speed + 0.99) + 1);
    play.skip = play.step;
    play.mult_cur = play.mult;
    return 0;
}

