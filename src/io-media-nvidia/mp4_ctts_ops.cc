/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
/* asmtree-syms: s_082b32b8=0x082b32b8 */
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

struct Mp4CttsEntry {
    u32 sample_count;
    u32 decoding_offset;
};

struct Mp4CttsAtom : Mp4Atom {
    u32 version;
    u32 flags;
    int (*add_samples)(Mp4CttsAtom *self, u32 sample_number, u32 sample_count, char **offsets);
    int (*get_offset)(Mp4Atom *s, u32 sample_number, u32 *out);
    void *entry_list;
    Mp4CttsEntry *current_entry;
    u32 final_sample_number;
};

extern const char s_082b32b8[] __asm__("s_082b32b8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(Mp4Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(Mp4Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_make_list(void **list) __asm__("FUN_08133900");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_handle_size(char **h, u32 *size) __asm__("FUN_081348a0");

void ctts_destroy(Mp4Atom *s) __asm__("FUN_0813bf40");
int ctts_get_offset(Mp4Atom *s, u32 sample_number, u32 *out) __asm__("FUN_0813c000");
int ctts_add_samples(Mp4CttsAtom *self, u32 sample_number, u32 sample_count, char **offsets) __asm__("FUN_0813c0a0");
int ctts_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0813c200");
int ctts_calc_size(Mp4Atom *s) __asm__("FUN_0813c320");
int ctts_read(Mp4Atom *s, Mp4Atom *proto, Mp4Stream *is) __asm__("FUN_0813c380");
int ctts_add_sample(Mp4CttsAtom *self, u32 offset) __asm__("FUN_0813c4c0");

int mp4_create_ctts_atom(Mp4CttsAtom **outAtom) __asm__("FUN_0813bea0");
int mp4_create_ctts_atom(Mp4CttsAtom **outAtom)
{
    int err;
    Mp4CttsAtom *self;
    self = (Mp4CttsAtom *)mp4_calloc(sizeof(Mp4CttsAtom));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    err = mp4_make_list(&self->entry_list);
    if (err)
        goto bail;
    self->type = 0x63747473;
    self->name = s_082b32b8;
    self->create_from = ctts_read;
    self->destroy = ctts_destroy;
    self->get_offset = ctts_get_offset;
    self->calc_size = ctts_calc_size;
    self->serialize = ctts_serialize;
    self->add_samples = ctts_add_samples;
    *outAtom = self;
bail:
    return err;
}

void ctts_destroy(Mp4Atom *s)
{
    int err;
    u32 i;
    Mp4CttsAtom *self;
    self = (Mp4CttsAtom *)s;
    if (self == 0) {
        err = -2;
        goto bail;
    }
    if (self->entry_list) {
        u32 entryCount;
        err = mp4_list_count(self->entry_list, &entryCount);
        if (err)
            goto bail;
        for (i = 0; i < entryCount; i++) {
            void *p;
            err = mp4_list_entry(self->entry_list, i, &p);
            if (err)
                goto bail;
            mp4_free(p);
        }
        err = mp4_list_destroy(self->entry_list);
        if (err)
            goto bail;
        self->entry_list = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

