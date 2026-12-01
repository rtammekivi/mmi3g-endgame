/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

extern "C" void *memcpy(void *d, const void *s, u32 n);

struct Mp4InStream {
    u32 available;
    char pad[40];
    char *ptr;
};

struct Mp4Ftyp {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    Mp4Ftyp *super;
    int (*create)(Mp4Ftyp *a, Mp4Ftyp *proto, Mp4InStream *s);
    const char *(*get_name)(Mp4Ftyp *a);
    int (*serialize)(Mp4Ftyp *a, char *buf);
    int (*calc_size)(Mp4Ftyp *a);
    void (*destroy)(Mp4Ftyp *a);
    int (*add_standard)(Mp4Ftyp *a, u32 standard);
    u32 brand;
    u32 minor_version;
    u32 item_count;
    u32 *list;
};

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_serialize_base_atom(Mp4Ftyp *a, char *buf) __asm__("FUN_08137300");
int mp4_calc_base_atom_size(Mp4Ftyp *a) __asm__("FUN_08137500");

static inline int read32(Mp4InStream *is, u32 *out)
{
    char *p = (char *)out;
    p[0] = is->ptr[3];
    p[1] = is->ptr[2];
    p[2] = is->ptr[1];
    p[3] = is->ptr[0];
    is->ptr += 4;
    is->available -= 4;
    return 0;
}

#define GET32(dst) \
    err = read32(is, &(dst)); \
    if (err) \
        goto bail; \
    self->bytes_read += 4

int ftyp_create(Mp4Ftyp *self, Mp4Ftyp *proto, Mp4InStream *is) __asm__("FUN_08138320");
int ftyp_create(Mp4Ftyp *self, Mp4Ftyp *proto, Mp4InStream *is)
{
    int err;
    u32 items;
    int bytes_to_read;
    items = 0;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create(self, proto, is);
    if (err)
        goto bail;
    GET32(self->brand);
    GET32(self->minor_version);
    bytes_to_read = self->size - self->bytes_read;
    if (bytes_to_read < 4) {
        self->item_count = 0;
        if (self->list) {
            mp4_free(self->list);
            self->list = 0;
        }
        return 0;
    }
    if (self->list)
        mp4_free(self->list);
    self->list = (u32 *)mp4_calloc(bytes_to_read);
    if (self->list == 0) {
        err = -3;
        goto bail;
    }
again:
    if (bytes_to_read > 0) {
        if (bytes_to_read < 4) {
            err = -6;
            goto bail;
        }
        GET32(self->list[items]);
        items++;
        bytes_to_read = self->size - self->bytes_read;
        __asm__ volatile ("" : : "r" (bytes_to_read));
        goto again;
    }
    self->item_count = items;
bail:
    return err;
}
