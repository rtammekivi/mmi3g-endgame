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

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void *mp4_realloc(void *p, u32 n) __asm__("FUN_0816ff00");
void mp4_free(void *p) __asm__("FUN_0816ff20");

#define GET32(m) \
    { \
        u8 *d_ = (u8 *)&self->m; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4


int mp4_tref_type_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08218a00");
int mp4_tref_type_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    long bytes_to_read;
    u32 i;
    Mp4TrefType *self = (Mp4TrefType *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    err = self->super->create_from(s, proto, is);
    bytes_to_read = s->size - s->bytes_read;
    self->track_id_count = bytes_to_read / sizeof(u32);
    self->track_ids = (u32 *)mp4_calloc(bytes_to_read);
    if (self->track_ids == 0) {
        err = -3;
        goto bail;
    }
    for (i = 0; i < self->track_id_count; i++) {
        GET32(track_ids[i]);
        err = 0;
    }
bail:
    if (err && self->track_ids)
        mp4_free(self->track_ids);
    return err;
}

int mp4_tref_type_add_track_id(Mp4TrefType *self, u32 track_id) __asm__("FUN_08218b00");
int mp4_tref_type_add_track_id(Mp4TrefType *self, u32 track_id)
{
    int err;
    u32 i;
    err = 0;
    if (track_id == 0) {
        err = -2;
        goto bail;
    }
    for (i = 0; i < self->track_id_count; i++) {
        if (self->track_ids[i] == track_id)
            return err;
    }
    self->track_ids = (u32 *)mp4_realloc(self->track_ids, (self->track_id_count + 1) * sizeof(u32));
    if (self->track_ids == 0) {
        err = -3;
        goto bail;
    }
    self->track_ids[self->track_id_count++] = track_id;
bail:
    return err;
}
