/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

int gq_stbl_add_samples(gq_Stbl *self, u32 sampleCount, u32 sampleOffset, char **durationsH, char **sizesH,
                        char **compositionOffsetsH, char **syncSamplesH)
{
    u32 beginningSampleNumber;
    u32 sampleDescriptionIndex;
    gq_Stsd *stsd;
    gq_Stts *stts;
    gq_Stsz *stsz;
    gq_Stsc *stsc;
    gq_Stco *stco;
    gq_Ctts *ctts;
    gq_Stss *stss;
    int err;

    err = 0;
    stsd = (gq_Stsd *)self->SampleDescription;
    if (stsd == 0)
        BAILWITHERROR(-8)
    stts = (gq_Stts *)self->TimeToSample;
    if (stts == 0)
        BAILWITHERROR(-8)
    stsz = (gq_Stsz *)self->SampleSize;
    if (stsz == 0)
        BAILWITHERROR(-8)
    stsc = (gq_Stsc *)self->SampleToChunk;
    if (stsc == 0)
        BAILWITHERROR(-8)
    stco = (gq_Stco *)self->ChunkOffset;
    if (stco == 0)
        BAILWITHERROR(-8)
    ctts = 0;
    if (compositionOffsetsH != 0) {
        if (self->CompositionOffset == 0) {
            err = mp4_create_ctts_atom(&ctts);
            if (err)
                goto bail;
            err = gq_stbl_add_atom(self, ctts);
            if (err)
                goto bail;
        }
        ctts = (gq_Ctts *)self->CompositionOffset;
    }
    stss = 0;
    if (syncSamplesH != 0) {
        if (self->SyncSample == 0) {
            u32 samplesInHandle;
            err = mp4_handle_size(syncSamplesH, &samplesInHandle);
            if (err)
                goto bail;
            samplesInHandle /= 4;
            if (samplesInHandle != sampleCount) {
                err = mp4_create_stss_atom(&stss);
                if (err)
                    goto bail;
                err = gq_stbl_add_atom(self, stss);
                if (err)
                    goto bail;
            }
        }
        stss = (gq_Stss *)self->SyncSample;
    }
    beginningSampleNumber = stsz->sampleCount + 1;
    err = stts->addSamples(stts, sampleCount, durationsH);
    if (err)
        goto bail;
    if (ctts) {
        err = ctts->addSamples(ctts, beginningSampleNumber, sampleCount, compositionOffsetsH);
        if (err)
            goto bail;
    }
    if (stss) {
        err = stss->addSamples(stss, beginningSampleNumber, sampleCount, syncSamplesH);
        if (err)
            goto bail;
    }
    sampleDescriptionIndex = stsd->getEntryCount(stsd);
    if (sampleDescriptionIndex == 0)
        BAILWITHERROR(-8)
    err = stsz->addSamples(stsz, sampleCount, sizesH);
    if (err)
        goto bail;
    err = stsc->setEntry(stsc, beginningSampleNumber, sampleCount, sampleDescriptionIndex);
    if (err)
        goto bail;
    err = stco->addOffset(stco, sampleOffset);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_stbl_serialize(gq_Atom *s, char *buffer)
{
    int err;
    gq_Stbl *self = (gq_Stbl *)s;
    err = mp4_serialize_base_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    if (self->atomList) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atomList, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                if (self->bytes_written + a->size > self->size) {
                    err = -4;
                    goto bail;
                }
                err = a->serialize(a, buffer);
                if (err)
                    goto bail;
                self->bytes_written += a->bytes_written;
                buffer += a->bytes_written;
            }
        }
    }
bail:
    return err;
}

int gq_stbl_calc_size(gq_Atom *s)
{
    int err;
    gq_Stbl *self = (gq_Stbl *)s;
    err = mp4_calc_base_size(s);
    if (err)
        goto bail;
    if (self->atomList) {
        u32 n;
        u32 i;
        err = mp4_list_count(self->atomList, &n);
        if (err)
            goto bail;
        for (i = 0; i < n; i++) {
            gq_Atom *a;
            err = mp4_list_entry(self->atomList, i, (void **)&a);
            if (err)
                goto bail;
            if (a) {
                err = a->calc_size(a);
                if (err)
                    goto bail;
                self->size += a->size;
            }
        }
    }
bail:
    return err;
}

int gq_stbl_setup_new(gq_Stbl *self)
{
    int err;
    gq_Stts *stts;
    gq_Stsd *stsd;
    gq_Stsz *stsz;
    gq_Stsc *stsc;
    gq_Stco *stco;
    err = 0;
    err = mp4_create_stts_atom(&stts);
    if (err)
        goto bail;
    err = mp4_create_stsd_atom(&stsd);
    if (err)
        goto bail;
    err = mp4_create_stsz_atom(&stsz);
    if (err)
        goto bail;
    err = mp4_create_stsc_atom(&stsc);
    if (err)
        goto bail;
    err = mp4_create_stco_atom(&stco);
    if (err)
        goto bail;
    err = gq_stbl_add_atom(self, stts);
    if (err)
        goto bail;
    err = gq_stbl_add_atom(self, stsd);
    if (err)
        goto bail;
    err = gq_stbl_add_atom(self, stsz);
    if (err)
        goto bail;
    err = gq_stbl_add_atom(self, stsc);
    if (err)
        goto bail;
    err = gq_stbl_add_atom(self, stco);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_stbl_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    gq_Atom *self = s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
next:
    if (self->bytes_read < self->size) {
        gq_Atom *atom;
        err = mp4_parse_atom(is, &atom);
        if (err)
            goto bail;
        self->bytes_read += atom->size;
        err = gq_stbl_add_atom((gq_Stbl *)self, atom);
        if (err)
            goto bail;
        goto next;
    }
    if (self->bytes_read != self->size)
        err = -6;
bail:
    return err;
}

#define ADDCASE(t, atomName) \
    case t: \
        if (self->atomName) \
            BAILWITHERROR(-6) \
        self->atomName = atom; \
        break

int gq_stbl_add_atom(gq_Stbl *self, gq_Atom *atom)
{
    int err;
    err = 0;
    err = mp4_list_add(atom, self->atomList);
    if (err)
        goto bail;
    switch (atom->type) {
        ADDCASE(0x73747473, TimeToSample);
        ADDCASE(0x63747473, CompositionOffset);
        ADDCASE(0x73747373, SyncSample);
        ADDCASE(0x73747364, SampleDescription);
        ADDCASE(0x7374737a, SampleSize);
        ADDCASE(0x73747363, SampleToChunk);
    case 0x636f3634:
        ADDCASE(0x7374636f, ChunkOffset);
        ADDCASE(0x73747368, ShadowSync);
        ADDCASE(0x73746470, DegradationPriority);
    }
bail:
    return err;
}
