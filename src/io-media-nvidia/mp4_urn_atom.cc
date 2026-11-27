/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: strlen=0x08045d20 memcpy=0x0804524c s_082b32ec=0x082b32ec */
typedef unsigned u32;
typedef unsigned char u8;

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

struct Mp4Mdat : Mp4Atom {
    int (*add_data)(Mp4Mdat *self, char **h);
};

struct Mp4Urn : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_offset)(Mp4Urn *self, u32 *out);
    int (*add_sample_ref)(Mp4Urn *self, unsigned long long offset, char **h);
    int (*add_samples)(Mp4Urn *self, char **h);
    Mp4Mdat *mdat;
    u32 offset;
    u32 reserved;
    char *name_urn;
    u32 location_length;
    char *data;
};

extern const char s_082b32ec[] __asm__("s_082b32ec");

extern "C" u32 strlen(const char *s);
extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");

void urn_destroy(Mp4Atom *s) __asm__("FUN_0813d280");
int urn_get_offset(Mp4Urn *self, u32 *out) __asm__("FUN_0813d300");
int urn_add_sample_ref(Mp4Urn *self, unsigned long long offset, char **h) __asm__("FUN_0813d340");
int urn_add_samples(Mp4Urn *self, char **h) __asm__("FUN_0813d360");
int urn_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813d3c0");
int urn_calc_size(Mp4Atom *s) __asm__("FUN_0813d4a0");
int urn_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813d520");

int mp4_create_urn_atom(Mp4Urn **outAtom) __asm__("FUN_0813d1e0");
int mp4_create_urn_atom(Mp4Urn **outAtom)
{
    int err;
    Mp4Urn *self;
    self = (Mp4Urn *)mp4_calloc(sizeof(Mp4Urn));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x75726e20;
    self->name = s_082b32ec;
    self->create_from = urn_read;
    self->destroy = urn_destroy;
    self->calc_size = urn_calc_size;
    self->serialize = urn_serialize;
    self->get_offset = urn_get_offset;
    self->add_samples = urn_add_samples;
    self->add_sample_ref = urn_add_sample_ref;
    *outAtom = self;
bail:
    return err;
}

void urn_destroy(Mp4Atom *s)
{
    int err;
    Mp4Urn *self;
    err = 0;
    self = (Mp4Urn *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->data) {
        mp4_free(self->data);
        self->data = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int urn_get_offset(Mp4Urn *self, u32 *out)
{
    int err;
    err = 0;
    if (out == 0) {
        err = -2;
        goto bail;
    }
    *out = self->offset;
bail:
    return err;
}

int urn_add_sample_ref(Mp4Urn *self, unsigned long long offset, char **h)
{
    int err;
    err = 0;
    if (self->mdat)
        err = -2;
    return err;
}

int urn_add_samples(Mp4Urn *self, char **h)
{
    int err;
    u32 size;
    err = mp4_handle_size(h, &size);
    if (err)
        goto bail;
    if (self->mdat) {
        err = self->mdat->add_data(self->mdat, h);
        if (err)
            goto bail;
    }
    self->offset += size;
bail:
    return err;
}

int urn_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 len;
    Mp4Urn *self = (Mp4Urn *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if ((self->flags & 1) == 0) {
        if (self->name_urn) {
            len = strlen(self->name_urn) + 1;
            if (self->bytes_written + len > self->size) {
                err = -4;
                goto bail;
            }
            memcpy(buffer, self->name_urn, len);
            buffer += len;
            self->bytes_written += len;
            if (self->name) {
                len = strlen(self->name) + 1;
                if (self->bytes_written + len > self->size) {
                    err = -4;
                    goto bail;
                }
                memcpy(buffer, self->name, len);
                buffer += len;
                self->bytes_written += len;
            }
        }
    }
bail:
    return err;
}
