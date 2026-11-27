/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    unsigned long long size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Atom *super;
    int (*create_from)(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(Mp4Atom *self);
    int (*serialize)(Mp4Atom *self, char *buf);
    int (*calc_size)(Mp4Atom *self);
    void (*destroy)(Mp4Atom *self);
};

struct Mp4AudioSampleEntry : Mp4Atom {
    u32 data_ref_index;
    Mp4Atom *esd;
    char reserved1[6];
    char reserved2[6];
    u32 reserved3;
    u32 channels;
    u32 sample_size;
    u32 reserved5;
    u32 time_scale;
    char pad[40];
};

int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

int mp4_mp4a_calc_size(Mp4Atom *s) __asm__("FUN_0813ed00");
int mp4_mp4a_calc_size(Mp4Atom *s)
{
    int err;
    Mp4AudioSampleEntry *self;
    self = (Mp4AudioSampleEntry *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 28;
    if (self->esd) {
        err = self->esd->calc_size(self->esd);
        if (err)
            goto bail;
        self->size += self->esd->size;
    }
bail:
    return err;
}
