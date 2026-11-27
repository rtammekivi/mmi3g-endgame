/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b33e4=0x082b33e4 memcpy=0x0804524c */
typedef unsigned u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" void *memcpy(void *d, const void *s, u32 n);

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

struct Mp4AvcCAtom : Mp4Atom {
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
};

extern const char s_082b33e4[] __asm__("s_082b33e4");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *self) __asm__("FUN_08136540");
int mp4_serialize_base_fields(Mp4Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(Mp4Atom *self) __asm__("FUN_08137500");

void avcc_destroy(Mp4Atom *s) __asm__("FUN_08140300");
int avcc_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_08140460");
int avcc_calc_size(Mp4Atom *s) __asm__("FUN_08140680");
int avcc_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_08140700");

int mp4_create_avcc_atom(Mp4AvcCAtom **outAtom) __asm__("FUN_08140260");
int mp4_create_avcc_atom(Mp4AvcCAtom **outAtom)
{
    int err;
    Mp4AvcCAtom *self;
    self = (Mp4AvcCAtom *)mp4_calloc(sizeof(Mp4AvcCAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x61766343;
    self->name = s_082b33e4;
    self->destroy = avcc_destroy;
    self->create_from = avcc_read;
    self->calc_size = avcc_calc_size;
    self->serialize = avcc_serialize;
    *outAtom = self;
bail:
    return err;
}

void avcc_destroy(Mp4Atom *s)
{
    int i = 0;
    Mp4AvcCAtom *self = (Mp4AvcCAtom *)s;
    if (self->num_sps && self->sps) {
        for (i = 0; i < self->num_sps; i++) {
            if (self->sps[i])
                mp4_free(self->sps[i]);
        }
        if (self->sps_len)
            mp4_free(self->sps_len);
        mp4_free(self->sps);
    }
    if (self->num_pps && self->pps) {
        for (i = 0; i < self->num_pps; i++) {
            if (self->pps[i])
                mp4_free(self->pps[i]);
        }
        if (self->pps_len)
            mp4_free(self->pps_len);
        mp4_free(self->pps);
    }
    if (self->super)
        self->super->destroy(s);
}
