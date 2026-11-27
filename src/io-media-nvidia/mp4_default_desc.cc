/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;

extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct Mp4Stream {
    char pad[36];
    int (*read_data)(Mp4Stream *s, u32 n, char *out, const char *m);
};

struct Mp4DefaultDesc {
    u32 tag;
    u32 size;
    char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create)(Mp4DefaultDesc *d, Mp4Stream *s);
    int (*serialize)(Mp4DefaultDesc *d, char *buf);
    int (*calc_size)(Mp4DefaultDesc *d);
    void (*destroy)(Mp4DefaultDesc *d);
    u32 data_length;
    char *data;
};

extern const char s_name[] __asm__("s_082b2fd4");
extern const char s_data[] __asm__("s_082b2fec");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_encode_base_desc(Mp4DefaultDesc *d, char *buf) __asm__("FUN_0813e660");

int mp4_default_calc_size(Mp4DefaultDesc *d) __asm__("FUN_08135fe0");
int mp4_default_serialize(Mp4DefaultDesc *d, char *buf) __asm__("FUN_08136020");
int mp4_default_read(Mp4DefaultDesc *d, Mp4Stream *s) __asm__("FUN_08136080");
void mp4_default_destroy(Mp4DefaultDesc *d) __asm__("FUN_081360e0");

int mp4_default_desc_create(u32 tag, u32 size, u32 bytes_read, Mp4DefaultDesc **out) __asm__("FUN_08135f40");
int mp4_default_desc_create(u32 tag, u32 size, u32 bytes_read, Mp4DefaultDesc **out)
{
    int err;
    Mp4DefaultDesc *self;
    err = 0;
    self = (Mp4DefaultDesc *)mp4_calloc(sizeof(Mp4DefaultDesc));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    self->tag = tag;
    self->size = size;
    self->bytes_read = bytes_read;
    self->name = (char *)s_name;
    self->create = mp4_default_read;
    self->calc_size = mp4_default_calc_size;
    self->serialize = mp4_default_serialize;
    self->destroy = mp4_default_destroy;
    self->name = (char *)mp4_calloc(1);
    if (self->name == 0) {
        err = -3;
        goto bail;
    }
    *out = self;
bail:
    return err;
}

int mp4_default_calc_size(Mp4DefaultDesc *d)
{
    int err;
    err = 0;
    if (d == 0) {
        err = -2;
        goto bail;
    }
    d->size = d->data_length + 5;
bail:
    return err;
}

int mp4_default_serialize(Mp4DefaultDesc *d, char *buf)
{
    int err;
    err = -2;
    if (d == 0)
        goto bail;
    err = mp4_encode_base_desc(d, buf);
    if (err)
        goto bail;
    buf += 5;
    if (d->bytes_written + d->data_length > d->size) {
        err = -4;
        goto bail;
    }
    memcpy(buf, d->data, d->data_length);
    d->bytes_written += d->data_length;
bail:
    return err;
}

int mp4_default_read(Mp4DefaultDesc *d, Mp4Stream *s)
{
    int err;
    if (d == 0)
        return -2;
    d->data_length = d->size - d->bytes_read;
    d->data = (char *)mp4_calloc(d->data_length);
    if (d->data == 0)
        return -3;
    err = s->read_data(s, d->data_length, d->data, s_data);
    if (err)
        goto bail;
    d->bytes_read += d->data_length;
bail:
    return err;
}

void mp4_default_destroy(Mp4DefaultDesc *d)
{
    if (d->data) {
        mp4_free(d->data);
        d->data = 0;
    }
    if (d->name)
        mp4_free(d->name);
    mp4_free(d);
}
