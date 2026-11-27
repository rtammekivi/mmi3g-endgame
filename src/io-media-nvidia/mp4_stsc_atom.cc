/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[36];
    u8 *ptr;
};

struct gq_Atom {
    u32 type;
    u8 uuid[16];
    u32 size;
    u64 size64;
    u32 bytes_read;
    u32 bytes_written;
    const char *name;
    gq_Atom *super;
    int (*create_from)(gq_Atom *self, gq_Atom *proto, gq_Stream *is);
    const char *(*get_name)(gq_Atom *self);
    int (*serialize)(gq_Atom *self, char *buf);
    int (*calc_size)(gq_Atom *self);
    void (*destroy)(gq_Atom *self);
};

struct gq_StscEntry {
    u32 firstChunk;
    u32 samplesPerChunk;
    u32 sampleDescriptionIndex;
};

struct gq_SampleEntry : gq_Atom {
    u32 dataReferenceIndex;
};

struct gq_DataEntry : gq_Atom {
    u32 version;
    u32 flags;
};

struct gq_Stsd : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*v80)(void);
    int (*getEntry)(gq_Stsd *self, u32 index, gq_SampleEntry **outEntry);
};

struct gq_Dref : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*v80)(void);
    int (*v84)(void);
    int (*v88)(void);
    int (*v92)(void);
    int (*getEntry)(gq_Dref *self, u32 index, gq_DataEntry **outEntry);
};

struct gq_Stco : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*v80)(void);
    u32 entryCount;
    u32 *offsets;
};

struct gq_Stsc : gq_Atom {
    u32 version;
    u32 flags;
    int (*lookupSample)(gq_Atom *self, u32 sampleNumber, u32 *outChunkNumber, u32 *outSampleDescriptionIndex,
                        u32 *outFirstSampleNumberInChunk);
    int (*setEntry)(gq_Stsc *self, u32 firstChunkNumber, u32 sampleCount, u32 sampleDescriptionIndex);
    u32 (*getEntryCount)(gq_Stsc *self);
    int (*mdatMoved)(gq_Stsc *self, int mdatOffset, gq_Stsd *stsd, gq_Dref *dref, gq_Stco *stco);
    void *entryList;
    u32 foundEntryNumber;
    u32 foundEntryFirstSampleNumber;
};

extern const char s_082bc188[] __asm__("s_082bc188");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

u32 gq_stsc_get_entry_count(gq_Stsc *self) __asm__("FUN_0821be80");
void gq_stsc_destroy(gq_Atom *s) __asm__("FUN_0821bec0");
int gq_stsc_set_entry(gq_Stsc *self, u32 firstChunkNumber, u32 sampleCount, u32 sampleDescriptionIndex) __asm__("FUN_0821bf80");
int gq_stsc_mdat_moved(gq_Stsc *self, int mdatOffset, gq_Stsd *stsd, gq_Dref *dref, gq_Stco *stco) __asm__("FUN_0821bfe0");
int gq_stsc_lookup_sample(gq_Atom *s, u32 sampleNumber, u32 *outChunkNumber, u32 *outSampleDescriptionIndex,
                          u32 *outFirstSampleNumberInChunk) __asm__("FUN_0821c100");
int gq_stsc_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821c2a0");
int gq_stsc_calc_size(gq_Atom *s) __asm__("FUN_0821c400");
int gq_stsc_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821c460");

int mp4_create_stsc_atom(gq_Stsc **outAtom) __asm__("FUN_0821bde0");
int mp4_create_stsc_atom(gq_Stsc **outAtom)
{
    int err;
    gq_Stsc *self;
    self = (gq_Stsc *)mp4_calloc(sizeof(gq_Stsc));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    err = mp4_list_create(&self->entryList);
    if (err)
        goto bail;
    self->type = 0x73747363;
    self->name = s_082bc188;
    self->create_from = gq_stsc_read;
    self->destroy = gq_stsc_destroy;
    self->lookupSample = gq_stsc_lookup_sample;
    self->calc_size = gq_stsc_calc_size;
    self->serialize = gq_stsc_serialize;
    self->setEntry = gq_stsc_set_entry;
    self->getEntryCount = gq_stsc_get_entry_count;
    self->mdatMoved = gq_stsc_mdat_moved;
    *outAtom = self;
bail:
    return err;
}
