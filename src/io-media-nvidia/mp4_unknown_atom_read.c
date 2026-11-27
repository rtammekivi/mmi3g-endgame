/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct Mp4Stream *is, u32 n, char *buf, const char *msg);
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
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
} Mp4Atom;

typedef struct Mp4Unknown {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    struct Mp4Atom *super;
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, struct Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
    char *data;
    u32 data_size;
} Mp4Unknown;

extern const char s_082bc0c8[] __asm__("s_082bc0c8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int mp4_unknown_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08218740");
int mp4_unknown_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    long bytes_to_read;
    Mp4Unknown *self = (Mp4Unknown *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    bytes_to_read = s->size - s->bytes_read;
    self->data = (char *)mp4_calloc(bytes_to_read);
    if (self->data == 0) {
        err = -3;
        goto bail;
    }
    err = is->read_data(is, bytes_to_read, self->data, s_082bc0c8);
    if (err)
        goto bail;
    self->bytes_read += bytes_to_read;
    self->data_size = bytes_to_read;
bail:
    if (err && self->data)
        mp4_free(self->data);
    return err;
}
