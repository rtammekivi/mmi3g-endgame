/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[32];
    u8 *ptr;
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

struct Mp4StdpAtom : Mp4Atom {
    u32 version;
    u32 flags;
    unsigned long entry_count;
    u32 *priorities;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");

#define GET32(dst) \
    { \
        u8 *d_ = (u8 *)&dst; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int stdp_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813bda0");
int stdp_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 i;
    u32 *p;
    Mp4StdpAtom *self = (Mp4StdpAtom *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    {
        u8 *d_ = (u8 *)&self->entry_count;
        d_[0] = is->ptr[3];
        d_[1] = is->ptr[2];
        d_[2] = is->ptr[1];
        d_[3] = is->ptr[0];
    }
    is->ptr += 4;
    is->available -= 4;
    {
        u32 n = self->entry_count;
        self->bytes_read += 4;
        self->priorities = (u32 *)mp4_calloc(n * 4);
    }
    p = self->priorities;
    if (p == 0) {
        err = -3;
        goto bail;
    }
    for (i = 0; i < self->entry_count; i++) {
        u32 priority;
        GET32(priority)
        *p++ = priority;
    }
bail:
    return err;
}
