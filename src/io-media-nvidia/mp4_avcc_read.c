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

typedef struct Mp4AvcCAtom {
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
    u8 config_version;
    u8 profile;
    u8 compat;
    u8 level;
    u8 reserved1;
    u8 length_size;
    u8 reserved2;
    u8 num_sps;
    u16 *sps_len;
    u8 **sps;
    u8 num_pps;
    u16 *pps_len;
    u8 **pps;
} Mp4AvcCAtom;

extern const char s_082b33f0[] __asm__("s_082b33f0");
extern const char s_082b3408[] __asm__("s_082b3408");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");

#define GET8(dst) \
    { \
        u8 *d_ = (u8 *)&(dst); \
        d_[0] = is->ptr[0]; \
    } \
    is->ptr += 1; \
    is->available -= 1; \
    err = 0; \
    self->bytes_read += 1

#define GET16(dst) \
    { \
        u8 *d_ = (u8 *)&(dst); \
        d_[0] = is->ptr[1]; \
        d_[1] = is->ptr[0]; \
    } \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2; \
    err = 0

int avcc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08140700");
int avcc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is)
{
    int err;
    u8 x = 0;
    int i;
    Mp4AvcCAtom *self = (Mp4AvcCAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    self->super->create_from(s, proto, is);
    GET8(self->config_version);
    GET8(self->profile);
    GET8(self->compat);
    GET8(self->level);
    GET8(x);
    self->reserved1 = x >> 2;
    self->length_size = x & 3;
    GET8(x);
    self->reserved2 = (x >> 5) & 7;
    self->num_sps = x & 31;
    if (self->num_sps) {
        self->sps_len = (u16 *)mp4_calloc(self->num_sps * 2);
        if (self->sps_len == 0) {
            err = -3;
            goto bail;
        }
        self->sps = (u8 **)mp4_calloc(self->num_sps * 4);
        if (self->sps == 0) {
            err = -3;
            goto bail;
        }
        for (i = 0; i < self->num_sps; i++) {
            GET16(self->sps_len[i]);
            self->sps[i] = (u8 *)mp4_calloc(self->sps_len[i]);
            if (self->sps[i] == 0) {
                err = -3;
                goto bail;
            }
            err = is->read_data(is, self->sps_len[i], (char *)self->sps[i], s_082b3408);
            if (err)
                goto bail;
            self->bytes_read += self->sps_len[i];
        }
    }
    GET8(self->num_pps);
    if (self->num_pps) {
        self->pps_len = (u16 *)mp4_calloc(self->num_pps * 2);
        if (self->pps_len == 0) {
            err = -3;
            goto bail;
        }
        self->pps = (u8 **)mp4_calloc(self->num_pps * 4);
        if (self->pps == 0) {
            err = -3;
            goto bail;
        }
        for (i = 0; i < self->num_pps; i++) {
            GET16(self->pps_len[i]);
            self->pps[i] = (u8 *)mp4_calloc(self->pps_len[i]);
            if (self->pps[i] == 0) {
                err = -3;
                goto bail;
            }
            err = is->read_data(is, self->pps_len[i], (char *)self->pps[i], s_082b33f0);
            if (err)
                goto bail;
            self->bytes_read += self->pps_len[i];
        }
    }
bail:
    return err;
}

