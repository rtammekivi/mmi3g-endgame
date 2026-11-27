/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned long long u64;

struct Mp4RGB {
    u16 red;
    u16 green;
    u16 blue;
};

struct Mp4Mdhd {
    char pad[92];
    u32 time_scale;
    u64 duration;
    u32 language;
};

struct Mp4Vmhd {
    char pad[76];
    u32 mode;
    u32 color[3];
};

struct Mp4Smhd {
    char pad[76];
    u32 balance;
};

struct Mp4Stsz {
    char pad[92];
    u32 count;
};

struct Mp4Stbl {
    char pad[104];
    Mp4Stsz *stsz;
};

struct Mp4Minf {
    char pad[104];
    Mp4Stbl *stbl;
    void *header;
};

struct Mp4Media {
    char pad[80];
    int (*calc_duration)(Mp4Media *m);
    void *x84;
    void *x88;
    Mp4Mdhd *mdhd;
    void *x96;
    Mp4Minf *minf;
};

int mp4_media_handler(Mp4Media *m, u32 *type, void *name) __asm__("FUN_08132760");

int mp4_media_calc_duration(Mp4Media *m) __asm__("FUN_08131240");
int mp4_media_calc_duration(Mp4Media *m)
{
    int err;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    err = m->calc_duration(m);
bail:
    return err;
}

int mp4_media_set_language(Mp4Media *m, char *code) __asm__("FUN_08131260");
int mp4_media_set_language(Mp4Media *m, char *code)
{
    int err;
    Mp4Mdhd *mdhd;
    u32 lang;
    err = 0;
    if (m == 0 || code == 0) {
        err = -2;
        goto bail;
    }
    mdhd = m->mdhd;
    if (mdhd == 0) {
        err = -8;
        goto bail;
    }
    lang = (*code++ - 0x60) << 10;
    lang |= (*code++ - 0x60) << 5;
    lang |= *code - 0x60;
    mdhd->language = lang;
bail:
    return err;
}

int mp4_media_get_language(Mp4Media *m, char *code) __asm__("FUN_081312e0");
int mp4_media_get_language(Mp4Media *m, char *code)
{
    int err;
    Mp4Mdhd *mdhd;
    u32 lang;
    err = 0;
    if (m == 0 || code == 0) {
        err = -2;
        goto bail;
    }
    mdhd = m->mdhd;
    if (mdhd == 0) {
        err = -8;
        goto bail;
    }
    lang = mdhd->language;
    *code++ = ((lang >> 10) & 0x1f) + 0x60;
    *code++ = ((lang >> 5) & 0x1f) + 0x60;
    *code = (lang & 0x1f) + 0x60;
bail:
    return err;
}

int mp4_media_set_graphics_mode(Mp4Media *m, u32 mode, const Mp4RGB *color) __asm__("FUN_08131380");
int mp4_media_set_graphics_mode(Mp4Media *m, u32 mode, const Mp4RGB *color)
{
    int err;
    u32 type;
    Mp4Minf *minf;
    Mp4Vmhd *vmhd;
    err = 0;
    if (m == 0 || color == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_media_handler(m, &type, 0);
    if (err)
        goto bail;
    if (type != 0x76696465) {
        err = -1000;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    vmhd = (Mp4Vmhd *)minf->header;
    if (vmhd == 0) {
        err = -8;
        goto bail;
    }
    vmhd->mode = mode;
    vmhd->color[0] = color->red;
    vmhd->color[1] = color->green;
    vmhd->color[2] = color->blue;
bail:
    return err;
}

int mp4_media_get_graphics_mode(Mp4Media *m, u32 *mode, Mp4RGB *color) __asm__("FUN_08131440");
int mp4_media_get_graphics_mode(Mp4Media *m, u32 *mode, Mp4RGB *color)
{
    int err;
    u32 type;
    Mp4Minf *minf;
    Mp4Vmhd *vmhd;
    err = 0;
    if (m == 0 || color == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_media_handler(m, &type, 0);
    if (err)
        goto bail;
    if (type != 0x76696465) {
        err = -1000;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    vmhd = (Mp4Vmhd *)minf->header;
    if (vmhd == 0) {
        err = -8;
        goto bail;
    }
    *mode = vmhd->mode;
    color->red = vmhd->color[0];
    color->green = vmhd->color[1];
    color->blue = vmhd->color[2];
bail:
    return err;
}

int mp4_media_set_balance(Mp4Media *m, short balance) __asm__("FUN_08131500");
int mp4_media_set_balance(Mp4Media *m, short balance)
{
    int err;
    u32 type;
    Mp4Minf *minf;
    Mp4Smhd *smhd;
    err = 0;
    if (m == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_media_handler(m, &type, 0);
    if (err)
        goto bail;
    if (type != 0x736f756e) {
        err = -1000;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    smhd = (Mp4Smhd *)minf->header;
    if (smhd == 0) {
        err = -8;
        goto bail;
    }
    smhd->balance = balance;
bail:
    return err;
}

int mp4_media_get_balance(Mp4Media *m, short *balance) __asm__("FUN_08131580");
int mp4_media_get_balance(Mp4Media *m, short *balance)
{
    int err;
    u32 type;
    Mp4Minf *minf;
    Mp4Smhd *smhd;
    err = 0;
    if (m == 0 || balance == 0) {
        err = -2;
        goto bail;
    }
    err = mp4_media_handler(m, &type, 0);
    if (err)
        goto bail;
    if (type != 0x736f756e) {
        err = -1000;
        goto bail;
    }
    minf = m->minf;
    if (minf == 0) {
        err = -8;
        goto bail;
    }
    smhd = (Mp4Smhd *)minf->header;
    if (smhd == 0) {
        err = -8;
        goto bail;
    }
    *balance = smhd->balance;
bail:
    return err;
}

int mp4_media_time_scale(Mp4Media *m, u32 *scale) __asm__("FUN_08131600");
int mp4_media_time_scale(Mp4Media *m, u32 *scale)
{
    int err;
    Mp4Mdhd *mdhd;
    err = 0;
    if (m == 0 || scale == 0) {
        err = -2;
        goto bail;
    }
    mdhd = m->mdhd;
    if (mdhd == 0) {
        err = -8;
        goto bail;
    }
    *scale = mdhd->time_scale;
bail:
    return err;
}

int mp4_media_duration(Mp4Media *m, u64 *duration) __asm__("FUN_08131680");
int mp4_media_duration(Mp4Media *m, u64 *duration)
{
    int err;
    Mp4Mdhd *mdhd;
    err = 0;
    if (m == 0 || duration == 0) {
        err = -2;
        goto bail;
    }
    mdhd = m->mdhd;
    if (mdhd == 0) {
        err = -8;
        goto bail;
    }
    err = m->calc_duration(m);
    if (err)
        goto bail;
    *duration = mdhd->duration;
bail:
    return err;
}

int mp4_media_sample_count(Mp4Media *m, u32 *count) __asm__("FUN_081316e0");
int mp4_media_sample_count(Mp4Media *m, u32 *count)
{
    int err;
    Mp4Minf *minf;
    Mp4Stbl *stbl;
    Mp4Stsz *stsz;
    err = 0;
    if (m == 0 || count == 0) {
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
    stsz = stbl->stsz;
    if (stsz == 0) {
        err = -8;
        goto bail;
    }
    *count = stsz->count;
bail:
    return err;
}
