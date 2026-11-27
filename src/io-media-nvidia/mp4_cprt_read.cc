/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef unsigned char u8;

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

struct Mp4CprtAtom : Mp4Atom {
    u32 version;
    u32 flags;
    u32 language;
    char *notice;
};

extern const char s_notice[] __asm__("s_082b332c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

int cprt_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813dc00");

int cprt_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    int bytes_to_read;
    Mp4CprtAtom *self = (Mp4CprtAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    ((u8 *)&self->language)[0] = is->ptr[1];
    ((u8 *)&self->language)[1] = is->ptr[0];
    is->ptr += 2;
    is->available -= 2;
    self->bytes_read += 2;
    bytes_to_read = self->size - self->bytes_read;
    if (bytes_to_read < 0) {
        err = -6;
        goto bail;
    }
    if (bytes_to_read > 0) {
        self->notice = (char *)mp4_calloc(bytes_to_read);
        if (self->notice == 0) {
            err = -3;
            goto bail;
        }
        err = is->read_data(is, bytes_to_read, self->notice, s_notice);
        if (err)
            goto bail;
        self->bytes_read += bytes_to_read;
    }
bail:
    return err;
}

struct Mp4CrhdAtom : Mp4Atom {
    u32 version;
    u32 flags;
};

extern const char s_crhd_name[] __asm__("s_082b3334");

void crhd_destroy(Mp4Atom *s) __asm__("FUN_0813dd40");
int crhd_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813dd80");
int crhd_calc_size(Mp4Atom *s) __asm__("FUN_0813dda0");
int crhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813ddc0");

int mp4_create_crhd_atom(Mp4CrhdAtom **outAtom) __asm__("FUN_0813dcc0");
int mp4_create_crhd_atom(Mp4CrhdAtom **outAtom)
{
    int err;
    Mp4CrhdAtom *self;
    self = (Mp4CrhdAtom *)mp4_calloc(sizeof(Mp4CrhdAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x63726864;
    self->name = s_crhd_name;
    self->create_from = crhd_read;
    self->destroy = crhd_destroy;
    self->calc_size = crhd_calc_size;
    self->serialize = crhd_serialize;
    *outAtom = self;
bail:
    return err;
}

void crhd_destroy(Mp4Atom *s)
{
    int err;
    err = 0;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    if (s->super)
        s->super->destroy(s);
bail:
    return;
}

int crhd_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += s->bytes_written;
bail:
    return err;
}

int crhd_calc_size(Mp4Atom *s)
{
    int err;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
bail:
    return err;
}

int crhd_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    if (s == 0) {
        err = -2;
        goto bail;
    }
    err = s->super->create_from(s, proto, is);
    if (err)
        goto bail;
bail:
    return err;
}
