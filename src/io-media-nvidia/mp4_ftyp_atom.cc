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

void ftyp_destroy(Mp4Ftyp *self) __asm__("FUN_08138140");
void ftyp_destroy(Mp4Ftyp *self)
{
    int err;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->list) {
        mp4_free(self->list);
        self->list = 0;
    }
    if (self->super)
        self->super->destroy(self);
bail:
    return;
}

int ftyp_serialize(Mp4Ftyp *self, char *buffer) __asm__("FUN_081381c0");
int ftyp_serialize(Mp4Ftyp *self, char *buffer)
{
    int err;
    u32 i;
    err = mp4_serialize_base_atom(self, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, &self->brand, 4);
    buffer += 4;
    self->bytes_written += 4;
    if (self->bytes_written + 4 > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, &self->minor_version, 4);
    buffer += 4;
    self->bytes_written += 4;
    for (i = 0; i < self->item_count; i++) {
        if (self->bytes_written + 4 > self->size) {
            err = -4;
            goto bail;
        }
        memcpy(buffer, &self->list[i], 4);
        buffer += 4;
        self->bytes_written += 4;
    }
bail:
    return err;
}

int ftyp_calc_size(Mp4Ftyp *self) __asm__("FUN_08138280");
int ftyp_calc_size(Mp4Ftyp *self)
{
    int err;
    err = mp4_calc_base_atom_size(self);
    if (err)
        goto bail;
    self->size += 2 * 4;
    self->size += self->item_count * 4;
bail:
    return err;
}

int ftyp_add_standard(Mp4Ftyp *self, u32 standard) __asm__("FUN_081382c0");
int ftyp_add_standard(Mp4Ftyp *self, u32 standard)
{
    int err;
    err = 0;
    self->item_count++;
    self->list = (u32 *)mp4_realloc(self->list, self->item_count * 4);
    if (self->list == 0) {
        err = -3;
        goto bail;
    }
    self->list[self->item_count - 1] = standard;
bail:
    return err;
}
