/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b32a0=0x082b32a0 */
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

struct Mp4StdpAtom : Mp4Atom {
    u32 version;
    u32 flags;
    unsigned long entry_count;
    u32 *priorities;
};

extern const char s_082b32a0[] __asm__("s_082b32a0");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(Mp4Atom *self) __asm__("FUN_08137520");

void stdp_destroy(Mp4Atom *s) __asm__("FUN_0813bc60");
int stdp_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813bce0");
int stdp_calc_size(Mp4Atom *s) __asm__("FUN_0813bd60");
int stdp_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813bda0");

int mp4_create_stdp_atom(Mp4StdpAtom **outAtom) __asm__("FUN_0813bbe0");
int mp4_create_stdp_atom(Mp4StdpAtom **outAtom)
{
    int err;
    Mp4StdpAtom *self;
    self = (Mp4StdpAtom *)mp4_calloc(sizeof(Mp4StdpAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    self->type = 0x73746470;
    self->name = s_082b32a0;
    self->create_from = stdp_read;
    self->destroy = stdp_destroy;
    self->calc_size = stdp_calc_size;
    self->serialize = stdp_serialize;
    *outAtom = self;
bail:
    return err;
}

void stdp_destroy(Mp4Atom *s)
{
    int err;
    Mp4StdpAtom *self;
    err = 0;
    self = (Mp4StdpAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->priorities) {
        mp4_free(self->priorities);
        self->priorities = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int stdp_serialize(Mp4Atom *s, char *buffer)
{
    int err;
    u32 i;
    Mp4StdpAtom *self = (Mp4StdpAtom *)s;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    for (i = 0; i < self->entry_count; i++) {
        if (self->bytes_written + 2 > self->size) {
            err = -4;
            goto bail;
        }
        *buffer++ = (self->priorities[i] >> 8) & 0xff;
        *buffer++ = self->priorities[i] & 0xff;
        self->bytes_written += 2;
    }
bail:
    return err;
}

int stdp_calc_size(Mp4Atom *s)
{
    int err;
    Mp4StdpAtom *self = (Mp4StdpAtom *)s;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 2 * self->entry_count;
bail:
    return err;
}
