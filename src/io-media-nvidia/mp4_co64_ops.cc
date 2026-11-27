/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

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

struct Mp4Co64Atom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_chunk_offset)(Mp4Co64Atom *self, u32 index, u64 *out);
    int (*add_offset)(Mp4Co64Atom *self, u64 offset);
    unsigned long entry_count;
    u64 *offsets;
};

void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");

int co64_add_offset(Mp4Co64Atom *self, u64 offset) __asm__("FUN_0813e440");
int co64_add_offset(Mp4Co64Atom *self, u64 offset)
{
    int err;
    err = 0;
    self->entry_count++;
    self->offsets = (u64 *)mp4_realloc(self->offsets, self->entry_count * sizeof(u64));
    if (self->offsets == 0) {
        err = -3;
        goto bail;
    }
    ((u32 *)self->offsets)[self->entry_count - 1] = offset;
bail:
    return err;
}

int co64_get_chunk_offset(Mp4Co64Atom *self, u32 index, u64 *out) __asm__("FUN_0813e4c0");
int co64_get_chunk_offset(Mp4Co64Atom *self, u32 index, u64 *out)
{
    int err;
    err = 0;
    if (self == 0 || out == 0) {
        err = -2;
        goto bail;
    }
    if (index == 0)
        goto bad;
    if (index > self->entry_count) {
bad:
        err = -2;
        goto bail;
    }
    *out = self->offsets[index - 1];
bail:
    return err;
}
