/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: memcpy=0x0804524c s_082b3258=0x082b3258 s_082b3264=0x082b3264 */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct Mp4Stream {
    u32 available;
    u32 available_hi;
    u32 indent;
    char pad[24];
    int (*read_data)(struct Mp4Stream *is, u32 n, char *buf, const char *msg);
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
    int (*create_from)(struct Mp4Atom *self, struct Mp4Atom *proto, Mp4Stream *is);
    const char *(*get_name)(struct Mp4Atom *self);
    int (*serialize)(struct Mp4Atom *self, char *buf);
    int (*calc_size)(struct Mp4Atom *self);
    void (*destroy)(struct Mp4Atom *self);
    char *data;
    u32 data_size;
} Mp4Atom;

void *memcpy(void *d, const void *s, unsigned n);
extern const char s_082b3258[] __asm__("s_082b3258");
extern const char s_082b3264[] __asm__("s_082b3264");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void free_destroy(Mp4Atom *self) __asm__("FUN_0813a440");
int free_serialize(Mp4Atom *self, char *buffer) __asm__("FUN_0813a4c0");
int free_calc_size(Mp4Atom *self) __asm__("FUN_0813a520");
int free_read(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813a560");

int mp4_create_free_space_atom(Mp4Atom **outAtom) __asm__("FUN_0813a3a0");
int mp4_create_free_space_atom(Mp4Atom **outAtom)
{
    int err;
    Mp4Atom *self;
    self = (Mp4Atom *)mp4_calloc(sizeof(Mp4Atom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x66726565;
    self->name = s_082b3258;
    self->destroy = free_destroy;
    self->create_from = free_read;
    self->data = 0;
    self->calc_size = free_calc_size;
    self->serialize = free_serialize;
    *outAtom = self;
bail:
    return err;
}

void free_destroy(Mp4Atom *self)
{
    if (self->data) {
        mp4_free(self->data);
        self->data = 0;
    }
    if (self->super)
        self->super->destroy(self);
}

int free_serialize(Mp4Atom *self, char *buffer)
{
    int err;
    err = mp4_serialize_base_fields(self, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->bytes_written + self->data_size > self->size) {
        err = -4;
        goto bail;
    }
    memcpy(buffer, self->data, self->data_size);
    self->bytes_written += self->data_size;
bail:
    return err;
}

int free_calc_size(Mp4Atom *self)
{
    int err;
    err = mp4_calc_base_size(self);
    if (err)
        goto bail;
    self->size += self->data_size;
bail:
    return err;
}

int free_read(Mp4Atom *self, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u32 bytes_to_read;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(self, proto, is);
    bytes_to_read = self->size - self->bytes_read;
    if (bytes_to_read) {
        self->data = (char *)mp4_calloc(bytes_to_read);
        err = -3;
        if (self->data == 0)
            goto bail;
        err = is->read_data(is, bytes_to_read, self->data, s_082b3264);
        if (err)
            goto bail;
        self->bytes_read += bytes_to_read;
    } else
        self->data = 0;
    self->data_size = bytes_to_read;
bail:
    if (err && self && self->data)
        mp4_free(self->data);
    return err;
}
