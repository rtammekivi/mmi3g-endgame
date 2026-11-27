/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    void *msg;
    void *get_mapping;
    void *destroy;
    void *read8;
    void *read16;
    void *read32;
    void *read_data;
    char *base;
    u8 *ptr;
} Mp4Stream;

typedef struct Mp4Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, Mp4Stream *is);
    char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
} Mp4Atom;

typedef struct Mp4FullAtom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, Mp4Stream *is);
    char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
    u32 version;
    u32 flags;
} Mp4FullAtom;

void *memcpy(void *d, const void *s, unsigned n);
void mp4_free(void *p) __asm__("FUN_0816ff20");
int fullAtomCreateFromInputStream(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *inputStream) __asm__("FUN_081375e0");

#define GET32(dst) \
    { \
        u8 *d_ = (u8 *)&(dst); \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
        is->ptr += 4; \
        is->available -= 4; \
    }

static inline int base_read(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *inputStream)
{
    self->type = proto->type;
    memcpy(self->uuid, proto->uuid, 16);
    self->size = proto->size;
    self->size64 = proto->size64;
    self->bytes_read = proto->bytes_read;
    return 0;
}

int fullAtomCreateFromInputStream(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    Mp4FullAtom *self;
    int err;
    u32 val;
    self = (Mp4FullAtom *)s;

    err = base_read(s, proto, is);
    if (err) goto bail;
    GET32(val);
    self->bytes_read += 4;
    self->version = val >> 24;
    self->flags = val & 0xffffff;
bail:
    return err;
}
