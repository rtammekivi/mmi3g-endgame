/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

void *memcpy(void *d, const void *s, unsigned n);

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

int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

int avcc_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08140460");
int avcc_calc_size(Mp4Atom *s) __asm__("FUN_08140680");

int avcc_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    int i;
    Mp4AvcCAtom *self = (Mp4AvcCAtom *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    if (self->bytes_written + 1 > self->size)
        goto too_big;
    *buffer++ = self->config_version;
    self->bytes_written += 1;
    if (self->bytes_written + 1 > self->size)
        goto too_big;
    *buffer++ = self->profile;
    self->bytes_written += 1;
    if (self->bytes_written + 1 > self->size)
        goto too_big;
    *buffer++ = self->compat;
    self->bytes_written += 1;
    if (self->bytes_written + 1 > self->size)
        goto too_big;
    *buffer++ = self->level;
    self->bytes_written += 1;
    {
        u8 v = (self->reserved1 << 2) | (self->length_size & 3);
        if (self->bytes_written + 1 > self->size)
            goto too_big;
        *buffer++ = v;
        self->bytes_written += 1;
    }
    {
        u8 v = (self->reserved2 << 5) | (self->num_sps & 31);
        if (self->bytes_written + 1 > self->size)
            goto too_big;
        *buffer++ = v;
        self->bytes_written += 1;
    }
    if (self->num_sps) {
        for (i = 0; i < self->num_sps; i++) {
            if (self->bytes_written + 2 > self->size)
                goto too_big;
            *buffer++ = self->sps_len[i] >> 8;
            *buffer++ = self->sps_len[i];
            self->bytes_written += 2;
            if (self->bytes_written + self->sps_len[i] > self->size)
                goto too_big;
            memcpy(buffer, self->sps[i], self->sps_len[i]);
            buffer += self->sps_len[i];
            self->bytes_written += self->sps_len[i];
        }
    }
    if (self->bytes_written + 1 > self->size)
        goto too_big;
    *buffer++ = self->num_pps;
    self->bytes_written += 1;
    if (self->num_pps) {
        for (i = 0; i < self->num_pps; i++) {
            if (self->bytes_written + 2 > self->size)
                goto too_big;
            *buffer++ = self->pps_len[i] >> 8;
            *buffer++ = self->pps_len[i];
            self->bytes_written += 2;
            if (self->bytes_written + self->pps_len[i] > self->size)
                goto too_big;
            memcpy(buffer, self->pps[i], self->pps_len[i]);
            buffer += self->pps_len[i];
            self->bytes_written += self->pps_len[i];
        }
    }
bail:
    return err;
too_big:
    err = -4;
    goto bail;
}

int avcc_calc_size(Mp4Atom *s)
{
    int err;
    int i;
    Mp4AvcCAtom *self = (Mp4AvcCAtom *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    self->size += 6;
    self->size += 2 * self->num_sps;
    for (i = 0; i < self->num_sps; i++)
        self->size += self->sps_len[i];
    self->size += 1;
    self->size += 2 * self->num_pps;
    for (i = 0; i < self->num_sps; i++)
        self->size += self->pps_len[i];
bail:
    return err;
}
