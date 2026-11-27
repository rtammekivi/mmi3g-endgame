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

struct Mp4UrnEntry {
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
    u32 version;
    u32 flags;
    void *get_offset;
    void *add_sample_ref;
    void *add_samples;
    void *mdat;
    u32 offset;
    u32 location_length;
    char *location;
    u32 name_length;
    char *name_urn;
};

extern const char s_name_urn[] __asm__("s_082b32fc");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

int urn_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813d520");
int urn_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *inputStream)
{
    int err;
    long bytesToRead;
    Mp4UrnEntry *self = (Mp4UrnEntry *)s;

    err = 0;
    if (self == 0) { err = -2; goto bail; }
    err = self->super->create_from(s, proto, inputStream);
    if (err) goto bail;
    bytesToRead = self->size - self->bytes_read;
    if (bytesToRead < 0) { err = -6; goto bail; }

    self->name_urn = (char *)mp4_calloc(bytesToRead);
    if (self->name_urn == 0) { err = -3; goto bail; }
    if (bytesToRead) {
        char *cp = self->name_urn;
        self->location = 0;
        err = inputStream->read_data(inputStream, bytesToRead, self->name_urn, s_name_urn);
        if (err) goto bail;
        self->bytes_read += bytesToRead;
        self->location_length = bytesToRead;
        while (bytesToRead-- > 0) {
            self->name_length++;
            if (*cp++ == 0) {
                self->location = cp;
                break;
            }
        }
        self->location_length -= self->name_length;
        if (self->location == 0) { err = -6; goto bail; }
    }
    else
        self->location = self->name_urn;
bail:
    if (err && self) {
        if (self->name_urn) mp4_free(self->name_urn);
    }
    return err;
}
