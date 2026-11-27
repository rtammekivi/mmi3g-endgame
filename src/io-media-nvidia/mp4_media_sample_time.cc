/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;
typedef int s32;
typedef unsigned long long u64;

struct Mp4Stts {
    char pad[76];
    int (*get_time)(Mp4Stts *a, u32 n, u64 *dts, s32 *dur);
};

struct Mp4Ctts {
    char pad[80];
    int (*get_offset)(Mp4Ctts *a, u32 n, s32 *off);
};

struct Mp4Stbl {
    char pad[88];
    Mp4Stts *stts;
    Mp4Ctts *ctts;
};

struct Mp4Minf {
    char pad[104];
    Mp4Stbl *stbl;
};

struct Mp4Media {
    char pad[100];
    Mp4Minf *minf;
};

int mp4_media_dts(Mp4Media *m, u32 n, u64 *dts_out, u64 *cts_out, s32 *dur_out) __asm__("FUN_08133220");
int mp4_media_dts(Mp4Media *m, u32 n, u64 *dts_out, u64 *cts_out, s32 *dur_out)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stts *stts;
    Mp4Ctts *ctts;
    u64 dts;
    s32 dur;
    s32 off;
    err = 0;
    if (m == 0 || n == 0) {
        err = -2;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    stbl = minf->stbl;
    if (stbl == 0) {
        err = -8;
        goto bail;
    }
    stts = stbl->stts;
    if (stts == 0) {
        err = -8;
        goto bail;
    }
    ctts = stbl->ctts;
    err = stts->get_time(stts, n, &dts, &dur);
    if (err)
        goto bail;
    if (ctts) if (cts_out) {
        err = ctts->get_offset(ctts, n, &off);
        if (err)
            goto bail;
        *cts_out = dts - off;
    }
    if (dts_out)
        *dts_out = dts;
    if (dur_out)
        *dur_out = dur;
bail:
    return err;
}
