/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

struct Mp4Stream;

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

typedef struct Mp4TrefType {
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
    int (*add_track_id)(struct Mp4TrefType *self, u32 track_id);
    u32 track_id_count;
    u32 *track_ids;
} Mp4TrefType;

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

#define PUT_CHECK(n) \
    if (self->bytes_written + (n) > self->size) { \
        err = -4; \
        goto bail; \
    }

#define PUT32(m) \
    PUT_CHECK(4) \
    *buffer++ = (self->m >> 24) & 0xff; \
    *buffer++ = (self->m >> 16) & 0xff; \
    *buffer++ = (self->m >> 8) & 0xff; \
    *buffer++ = self->m & 0xff; \
    self->bytes_written += 4;

extern const char s_082bc0dc[] __asm__("s_082bc0dc");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");

void mp4_tref_type_destroy(Mp4Atom *s) __asm__("FUN_082188a0");
int mp4_tref_type_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08218920");
int mp4_tref_type_calc_size(Mp4Atom *s) __asm__("FUN_082189c0");
int mp4_tref_type_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_08218a00");
int mp4_tref_type_add_track_id(Mp4TrefType *self, u32 track_id) __asm__("FUN_08218b00");

int mp4_create_tref_type_atom(u32 atom_type, Mp4TrefType **out) __asm__("FUN_08218800");
int mp4_create_tref_type_atom(u32 atom_type, Mp4TrefType **out)
{
    int err;
    Mp4TrefType *self;
    self = (Mp4TrefType *)mp4_calloc(sizeof(Mp4TrefType));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = atom_type;
    self->name = s_082bc0dc;
    self->destroy = mp4_tref_type_destroy;
    self->create_from = mp4_tref_type_read;
    self->calc_size = mp4_tref_type_calc_size;
    self->serialize = mp4_tref_type_serialize;
    self->add_track_id = mp4_tref_type_add_track_id;
    *out = self;
bail:
    return err;
}

void mp4_tref_type_destroy(Mp4Atom *s)
{
    Mp4TrefType *self;
    self = (Mp4TrefType *)s;
    if (self->track_ids) {
        mp4_free(self->track_ids);
        self->track_ids = 0;
    }
    if (self->super)
        self->super->destroy(s);
}

int mp4_tref_type_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    Mp4TrefType *self;
    self = (Mp4TrefType *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    for (i = 0; i < self->track_id_count; i++) {
        PUT32(track_ids[i])
    }
bail:
    return err;
}

int mp4_tref_type_calc_size(Mp4Atom *s)
{
    int err;
    Mp4TrefType *self;
    self = (Mp4TrefType *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += self->track_id_count * sizeof(u32);
bail:
    return err;
}
