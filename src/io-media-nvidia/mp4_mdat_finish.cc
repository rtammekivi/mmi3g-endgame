/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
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

struct Mp4MdatAtom : Mp4Atom {
    int (*add_data)(Mp4MdatAtom *self, char **h);
    int (*write_to_file)(Mp4MdatAtom *self, void *fp);
    char *data;
    u64 data_size;
    void *fp;
    char filename[0x4100];
    u32 x415c;
};



u64 mp4_fwrite(const void *p, u64 size, void *fp, u64 n) __asm__("FUN_082244c0");
int mp4_fclose(void *fp) __asm__("FUN_082244e0");
int mp4_fseek(void *fp, long off, int whence) __asm__("FUN_08224500");


static inline void gr_put32(u32 v, void *fp)
{
    int i;
    for (i = 3; i >= 0; i--)
        mp4_fwrite((char *)&v + i, 1, fp, 1);
}

int gr_mdat_finish(Mp4MdatAtom *self) __asm__("FUN_08221900");
int gr_mdat_finish(Mp4MdatAtom *self)
{
    int err;
    err = 0;
    if (self == 0 || self->fp == 0) {
        err = -2;
        goto bail;
    }
    mp4_fseek(self->fp, 24, 0);
    gr_put32(self->data_size + 8, self->fp);
    if (mp4_fclose(self->fp))
        err = -2;
bail:
    return err;
}

