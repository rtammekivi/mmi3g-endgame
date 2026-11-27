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

struct Mp4AmrSampleEntry : Mp4Atom {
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
    Mp4Atom *damr;
};

int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

int mp4_samr_calc_size(Mp4Atom *s) __asm__("FUN_0813fc20");
int mp4_samr_calc_size(Mp4Atom *s)
{
    int err;
    Mp4AmrSampleEntry *self;
    self = (Mp4AmrSampleEntry *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 28;
    if (self->damr) {
        err = self->damr->calc_size(self->damr);
        if (err)
            goto bail;
        self->size += self->damr->size;
    }
bail:
    return err;
}
