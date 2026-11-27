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

typedef struct Mp4Trak {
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
    void *moov;
    int (*add_atom)(struct Mp4Trak *self, Mp4Atom *atom);
    void *set_moov;
    void *set_mdat;
    void *new_media;
    void *set_enabled;
    void *get_enabled;
    void *calculate_duration;
    void *get_duration;
    void *set_matrix;
    void *get_matrix;
    void *set_layer;
    void *get_layer;
    void *set_dimensions;
    void *get_dimensions;
    void *set_volume;
    void *get_volume;
    void *mdat_arrived;
    u32 new_track_flags;
    Mp4Atom *mdat;
    Mp4Atom *track_header;
    Mp4Atom *track_media;
    Mp4Atom *track_edit_atom;
    Mp4Atom *track_references;
    void *atom_list;
} Mp4Trak;

typedef struct Mp4Mdia {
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
    void *x68[5];
    Mp4Atom *media_track;
} Mp4Mdia;

extern const char s_082bc124[] __asm__("s_082bc124");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(Mp4Atom *a) __asm__("FUN_08136540");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_create(void **out) __asm__("FUN_08133900");

void trak_destroy(Mp4Atom *s) __asm__("FUN_0821a100");
int trak_set_mdat() __asm__("FUN_0821a1e0");
int trak_set_moov() __asm__("FUN_0821a200");
int trak_new_media() __asm__("FUN_0821a220");
int trak_mdat_arrived() __asm__("FUN_0821a2a0");
int trak_calculate_duration() __asm__("FUN_0821a2c0");
int trak_get_duration() __asm__("FUN_0821a380");
int trak_set_matrix() __asm__("FUN_0821a3e0");
int trak_get_matrix() __asm__("FUN_0821a440");
int trak_set_layer() __asm__("FUN_0821a4a0");
int trak_get_layer() __asm__("FUN_0821a4e0");
int trak_set_dimensions() __asm__("FUN_0821a520");
int trak_get_dimensions() __asm__("FUN_0821a560");
int trak_set_volume() __asm__("FUN_0821a5a0");
int trak_get_volume() __asm__("FUN_0821a5e0");
int trak_set_enabled() __asm__("FUN_0821a620");
int trak_get_enabled() __asm__("FUN_0821a680");
int trak_serialize(Mp4Atom *s, char *buffer) __asm__("FUN_0821a6a0");
int trak_calc_size(Mp4Atom *s) __asm__("FUN_0821a760");
int trak_read(Mp4Atom *s, Mp4Atom *proto, struct Mp4Stream *is) __asm__("FUN_0821a820");

int trak_add_atom(Mp4Trak *self, Mp4Atom *atom) __asm__("FUN_08219ec0");
int trak_add_atom(Mp4Trak *self, Mp4Atom *atom)
{
    int err;
    err = 0;
    err = mp4_list_add(atom, self->atom_list);
    if (err)
        goto bail;
    switch (atom->type) {
    case 0x746b6864:
        if (self->track_header) {
            err = -6;
            goto bail;
        }
        self->track_header = atom;
        break;
    case 0x65647473:
        if (self->track_edit_atom) {
            err = -6;
            goto bail;
        }
        self->track_edit_atom = atom;
        break;
    case 0x74726566:
        if (self->track_references) {
            err = -6;
            goto bail;
        }
        self->track_references = atom;
        break;
    case 0x6d646961:
        if (self->track_media) {
            err = -6;
            goto bail;
        }
        self->track_media = atom;
        ((Mp4Mdia *)atom)->media_track = (Mp4Atom *)self;
        break;
    }
bail:
    return err;
}

int mp4_create_trak_atom(Mp4Trak **outAtom) __asm__("FUN_08219fc0");
int mp4_create_trak_atom(Mp4Trak **outAtom)
{
    int err;
    Mp4Trak *self;
    self = (Mp4Trak *)mp4_calloc(sizeof(Mp4Trak));
    if (self == 0) {
        err = -3;
        goto bail;
    }
    err = mp4_create_base_atom((Mp4Atom *)self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x7472616b;
    self->name = s_082bc124;
    self->create_from = trak_read;
    self->destroy = trak_destroy;
    self->add_atom = trak_add_atom;
    self->set_moov = trak_set_moov;
    self->set_mdat = trak_set_mdat;
    self->new_media = trak_new_media;
    self->set_enabled = trak_set_enabled;
    self->get_enabled = trak_get_enabled;
    err = mp4_list_create(&self->atom_list);
    if (err)
        goto bail;
    self->calc_size = trak_calc_size;
    self->serialize = trak_serialize;
    self->calculate_duration = trak_calculate_duration;
    self->get_duration = trak_get_duration;
    self->set_matrix = trak_set_matrix;
    self->get_matrix = trak_get_matrix;
    self->set_layer = trak_set_layer;
    self->get_layer = trak_get_layer;
    self->set_dimensions = trak_set_dimensions;
    self->get_dimensions = trak_get_dimensions;
    self->set_volume = trak_set_volume;
    self->get_volume = trak_get_volume;
    self->mdat_arrived = trak_mdat_arrived;
    *outAtom = self;
bail:
    return err;
}
