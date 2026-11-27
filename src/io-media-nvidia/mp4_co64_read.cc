/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void (*msg)(Mp4Stream *s, const char *m);
    void *get_mapping;
    void *destroy;
    int (*read8)(Mp4Stream *s, u32 *out, const char *m);
    int (*read16)(Mp4Stream *s, u32 *out, const char *m);
    int (*read32)(Mp4Stream *s, u32 *out, const char *m);
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
    char *base;
    u32 ptr;
};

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

struct Mp4Co64Atom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_chunk_offset)(Mp4Co64Atom *self, u32 index, u64 *out);
    int (*add_offset)(Mp4Co64Atom *self, u64 offset);
    u32 entry_count;
    u64 *offsets;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");

int co64_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813e520");
int co64_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 entries;
    Mp4Co64Atom *self = (Mp4Co64Atom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    {
        u8 *d_ = (u8 *)&self->entry_count;
        d_[0] = ((u8 *)is->ptr)[3];
        d_[1] = ((u8 *)is->ptr)[2];
        d_[2] = ((u8 *)is->ptr)[1];
        d_[3] = ((u8 *)is->ptr)[0];
    }
    is->ptr += 4;
    is->available -= 4;
    {
        u32 n = self->entry_count;
        self->bytes_read += 4;
        self->offsets = (u64 *)mp4_calloc(n * sizeof(u64));
    }
    if (self->offsets == 0) {
        err = -3;
        goto bail;
    }
    for (entries = 0; entries < self->entry_count; entries++) {
        u64 offset;
        {
            u8 *d_ = (u8 *)&offset;
            d_[0] = ((u8 *)is->ptr)[7];
            d_[1] = ((u8 *)is->ptr)[6];
            d_[2] = ((u8 *)is->ptr)[5];
            d_[3] = ((u8 *)is->ptr)[4];
            d_[4] = ((u8 *)is->ptr)[3];
            d_[5] = ((u8 *)is->ptr)[2];
            d_[6] = ((u8 *)is->ptr)[1];
            d_[7] = ((u8 *)is->ptr)[0];
        }
        is->ptr += 8;
        is->available -= 8;
        self->bytes_read += 8;
        self->offsets[entries] = offset;
    }
bail:
    return err;
}
