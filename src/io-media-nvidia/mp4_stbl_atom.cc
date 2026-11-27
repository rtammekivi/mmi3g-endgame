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

struct gq_Stts : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*v80)(void);
    int (*getTotalDuration)(gq_Stts *self, u32 *outDuration);
    int (*addSamples)(gq_Stts *self, u32 sampleCount, char **durationsH);
};

struct gq_Ctts : gq_Atom {
    u32 version;
    u32 flags;
    int (*addSamples)(gq_Ctts *self, u32 sampleNumber, u32 sampleCount, char **offsetsH);
};

struct gq_Stss : gq_Atom {
    u32 version;
    u32 flags;
    int (*addSamples)(gq_Stss *self, u32 beginningSampleNumber, u32 sampleCount, char **syncSamplesH);
};

struct gq_Stsd : gq_Atom {
    u32 version;
    u32 flags;
    int (*addEntry)(gq_Stsd *self, gq_Atom *entry);
    u32 (*getEntryCount)(gq_Stsd *self);
};

struct gq_Stsz : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*v80)(void);
    int (*addSamples)(gq_Stsz *self, u32 sampleCount, char **sizesH);
    u32 sampleSize;
    u32 sampleCount;
};

struct gq_Stsc : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*setEntry)(gq_Stsc *self, u32 firstChunkNumber, u32 sampleCount, u32 sampleDescriptionIndex);
};

struct gq_Stco : gq_Atom {
    u32 version;
    u32 flags;
    int (*v76)(void);
    int (*addOffset)(gq_Stco *self, u32 offset);
};

struct gq_SampleEntry : gq_Atom {
    u32 dataReferenceIndex;
};

struct gq_Stbl : gq_Atom {
    int (*setupNew)(gq_Stbl *self);
    int (*calculateDuration)(gq_Stbl *self, u32 *outDuration);
    int (*setSampleEntry)(gq_Stbl *self, gq_Atom *entry);
    int (*getCurrentDataReferenceIndex)(gq_Stbl *self, u32 *outDataReferenceIndex);
    int (*addSamples)(gq_Stbl *self, u32 sampleCount, u32 sampleOffset, char **durationsH, char **sizesH,
                      char **compositionOffsetsH, char **syncSamplesH);
    gq_Atom *TimeToSample;
    gq_Atom *CompositionOffset;
    gq_Atom *SyncSample;
    gq_Atom *SampleDescription;
    gq_Atom *SampleSize;
    gq_Atom *SampleToChunk;
    gq_Atom *ChunkOffset;
    gq_Atom *ShadowSync;
    gq_Atom *DegradationPriority;
    void *atomList;
    gq_Atom *currentSampleEntry;
};

extern const char s_082bc198[] __asm__("s_082bc198");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_base_atom(gq_Atom *a) __asm__("FUN_08136540");
int mp4_serialize_base_fields(gq_Atom *self, char *buffer) __asm__("FUN_08137300");
int mp4_calc_base_size(gq_Atom *self) __asm__("FUN_08137500");
int mp4_parse_atom(gq_Stream *is, gq_Atom **outAtom) __asm__("FUN_081374e0");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_create_stts_atom(gq_Stts **outAtom) __asm__("FUN_0821a8a0");
int mp4_create_stss_atom(gq_Stss **outAtom) __asm__("FUN_0821b240");
int mp4_create_stsc_atom(gq_Stsc **outAtom) __asm__("FUN_0821bde0");
int mp4_create_stsz_atom(gq_Stsz **outAtom) __asm__("FUN_0821cea0");
int mp4_create_stsd_atom(gq_Stsd **outAtom) __asm__("FUN_0821d520");
int mp4_create_ctts_atom(gq_Ctts **outAtom) __asm__("FUN_0813bea0");
int mp4_create_stco_atom(gq_Stco **outAtom) __asm__("FUN_0813dde0");

void gq_stbl_destroy(gq_Atom *s) __asm__("FUN_0821c6a0");
int gq_stbl_calculate_duration(gq_Stbl *self, u32 *outDuration) __asm__("FUN_0821c780");
int gq_stbl_set_sample_entry(gq_Stbl *self, gq_Atom *entry) __asm__("FUN_0821c7c0");
int gq_stbl_get_data_ref_index(gq_Stbl *self, u32 *outDataReferenceIndex) __asm__("FUN_0821c800");
int gq_stbl_add_samples(gq_Stbl *self, u32 sampleCount, u32 sampleOffset, char **durationsH, char **sizesH,
                        char **compositionOffsetsH, char **syncSamplesH) __asm__("FUN_0821c840");
int gq_stbl_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821ca00");
int gq_stbl_calc_size(gq_Atom *s) __asm__("FUN_0821cac0");
int gq_stbl_setup_new(gq_Stbl *self) __asm__("FUN_0821cb80");
int gq_stbl_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821cc40");
int gq_stbl_add_atom(gq_Stbl *self, gq_Atom *atom) __asm__("FUN_0821ccc0");

int mp4_create_stbl_atom(gq_Stbl **outAtom) __asm__("FUN_0821c5c0");
int mp4_create_stbl_atom(gq_Stbl **outAtom)
{
    int err;
    gq_Stbl *self;
    self = (gq_Stbl *)mp4_calloc(sizeof(gq_Stbl));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_base_atom(self);
    if (err) {
        mp4_free(self);
        goto bail;
    }
    self->type = 0x7374626c;
    self->name = s_082bc198;
    err = mp4_list_create(&self->atomList);
    if (err)
        goto bail;
    self->create_from = gq_stbl_read;
    self->destroy = gq_stbl_destroy;
    self->calc_size = gq_stbl_calc_size;
    self->calculateDuration = gq_stbl_calculate_duration;
    self->setSampleEntry = gq_stbl_set_sample_entry;
    self->serialize = gq_stbl_serialize;
    self->getCurrentDataReferenceIndex = gq_stbl_get_data_ref_index;
    self->addSamples = gq_stbl_add_samples;
    self->setupNew = gq_stbl_setup_new;
    *outAtom = self;
bail:
    return err;
}

void gq_stbl_destroy(gq_Atom *s)
{
    int err;
    gq_Stbl *self;
    u32 i;
    err = 0;
    self = (gq_Stbl *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    if (self->atomList) {
        u32 count;
        err = mp4_list_count(self->atomList, &count);
        if (err)
            goto bail;
        for (i = 0; i < count; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a)
                a->destroy(a);
        }
        err = mp4_list_destroy(self->atomList);
        if (err)
            goto bail;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gq_stbl_calculate_duration(gq_Stbl *self, u32 *outDuration)
{
    int err;
    gq_Stts *ctts;
    err = 0;
    if (outDuration == 0)
        BAILWITHERROR(-2)
    ctts = (gq_Stts *)self->TimeToSample;
    if (ctts == 0)
        BAILWITHERROR(-8)
    err = ctts->getTotalDuration(ctts, outDuration);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_stbl_set_sample_entry(gq_Stbl *self, gq_Atom *entry)
{
    int err;
    gq_Stsd *stsd;
    err = 0;
    if (entry == 0)
        BAILWITHERROR(-2)
    stsd = (gq_Stsd *)self->SampleDescription;
    if (stsd == 0)
        BAILWITHERROR(-8)
    err = stsd->addEntry(stsd, entry);
    if (err)
        goto bail;
    self->currentSampleEntry = entry;
bail:
    return err;
}

int gq_stbl_get_data_ref_index(gq_Stbl *self, u32 *outDataReferenceIndex)
{
    gq_SampleEntry *entry;
    int err;
    err = 0;
    entry = (gq_SampleEntry *)self->currentSampleEntry;
    if (entry == 0)
        BAILWITHERROR(-8)
    *outDataReferenceIndex = entry->dataReferenceIndex;
bail:
    return err;
}
