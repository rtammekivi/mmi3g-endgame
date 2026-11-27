/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: strlen=0x08045d20 memcpy=0x0804524c */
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

struct Mp4MdatAtom : Mp4Atom {
    int (*add_data)(Mp4MdatAtom *self, void *h);
    void *write_to_file;
    void *add_mdat;
    u32 data_offset;
};

struct Mp4DataEntry : Mp4Atom {
    u32 version;
    u32 flags;
    int (*get_offset)(Mp4DataEntry *self, u32 *out);
    int (*add_sample_ref)(Mp4DataEntry *self);
    int (*add_samples)(Mp4DataEntry *self, void *h);
    Mp4MdatAtom *mdat;
    u32 offset;
    u32 location_length;
    char *location;
};

extern const char s_url_name[] __asm__("s_082b3304");
extern const char s_location[] __asm__("s_082b3314");

extern "C" u32 strlen(const char *s);
extern "C" void *memcpy(void *d, const void *s, u32 n);
void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_get_handle_size(void *h, u32 *out) __asm__("FUN_081348a0");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void url_destroy(Mp4Atom *s) __asm__("FUN_0813d700");
int url_get_offset(Mp4DataEntry *self, u32 *out) __asm__("FUN_0813d780");
int url_add_sample_ref(Mp4DataEntry *self) __asm__("FUN_0813d7c0");
int url_add_samples(Mp4DataEntry *self, void *h) __asm__("FUN_0813d7e0");
int url_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813d840");
int url_calc_size(Mp4Atom *s) __asm__("FUN_0813d900");
int url_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813d960");

int mp4_create_url_entry(Mp4DataEntry **outAtom) __asm__("FUN_0813d660");
int mp4_create_url_entry(Mp4DataEntry **outAtom)
{
    int err;
    Mp4DataEntry *self;
    self = (Mp4DataEntry *)mp4_calloc(sizeof(Mp4DataEntry));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x75726c20;
    self->name = s_url_name;
    self->create_from = url_read;
    self->destroy = url_destroy;
    self->calc_size = url_calc_size;
    self->serialize = url_serialize;
    self->get_offset = url_get_offset;
    self->add_samples = url_add_samples;
    self->add_sample_ref = url_add_sample_ref;
    *outAtom = self;
bail:
    return err;
}

void url_destroy(Mp4Atom *s)
{
    int err;
    Mp4DataEntry *self = (Mp4DataEntry *)s;
    err = 0;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->location) {
        mp4_free(self->location);
        self->location = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int url_get_offset(Mp4DataEntry *self, u32 *out)
{
    int err;
    err = 0;
    if (out == 0) {
        err = -2;
        goto bail;
    }
    if (self->mdat)
        self->offset = self->mdat->data_offset;
    *out = self->offset;
bail:
    return err;
}

int url_add_sample_ref(Mp4DataEntry *self)
{
    int err;
    err = 0;
    if (self->mdat)
        err = -2;
    return err;
}

int url_add_samples(Mp4DataEntry *self, void *h)
{
    int err;
    u32 size;
    Mp4MdatAtom *mdat;
    err = mp4_get_handle_size(h, &size);
    if (err)
        goto bail;
    if (self->mdat) {
        mdat = self->mdat;
        err = mdat->add_data(mdat, h);
        if (err)
            goto bail;
        self->offset = mdat->data_offset;
    } else
        self->offset += size;
bail:
    return err;
}

int url_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    Mp4DataEntry *self = (Mp4DataEntry *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if ((self->flags & 1) == 0) {
        if (self->location) {
            u32 len = strlen(self->location) + 1;
            if (self->bytes_written + len > self->size) {
                err = -4;
                goto bail;
            }
            memcpy(buffer, self->location, len);
            self->bytes_written += len;
        }
    }
bail:
    return err;
}

int url_calc_size(Mp4Atom *s)
{
    int err;
    Mp4DataEntry *self = (Mp4DataEntry *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    if ((self->flags & 1) == 0) {
        if (self->location)
            self->size += 1 + strlen(self->location);
    }
bail:
    return err;
}

int url_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    int bytes_to_read;
    Mp4DataEntry *self = (Mp4DataEntry *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    bytes_to_read = self->size - self->bytes_read;
    if (bytes_to_read < 0) {
        err = -6;
        goto bail;
    }
    if (bytes_to_read > 0) {
        self->location = (char *)mp4_calloc(bytes_to_read);
        if (self->location == 0) {
            err = -3;
            goto bail;
        }
        err = is->read_data(is, bytes_to_read, self->location, s_location);
        if (err)
            goto bail;
        {
            u32 t = self->bytes_read;
            self->location_length = bytes_to_read;
            self->bytes_read = t + bytes_to_read;
        }
    }
bail:
    return err;
}
