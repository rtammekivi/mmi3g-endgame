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


static inline u32 gq_entry_count(gq_Stsc *self)
{
    u32 entryCount = 0;
    if (mp4_list_count(self->entryList, &entryCount))
        return 0;
    return entryCount;
}

void gq_stsc_destroy(gq_Atom *s)
{
    int err;
    u32 i;
    u32 entryCount;
    gq_Stsc *self;
    err = 0;
    self = (gq_Stsc *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    entryCount = gq_entry_count(self);
    if (entryCount) {
        for (i = 0; i < entryCount; i++) {
            gq_StscEntry *p;
            err = mp4_list_entry(self->entryList, i, (void **)&p);
            if (err)
                goto bail;
            if (p)
                mp4_free(p);
        }
    }
    mp4_list_destroy(self->entryList);
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gq_stsc_set_entry(gq_Stsc *self, u32 firstChunkNumber, u32 sampleCount, u32 sampleDescriptionIndex)
{
    gq_StscEntry *p;
    int err;
    err = 0;
    p = (gq_StscEntry *)mp4_calloc(sizeof(gq_StscEntry));
    if (p == 0)
        BAILWITHERROR(-3)
    p->firstChunk = firstChunkNumber;
    p->samplesPerChunk = sampleCount;
    p->sampleDescriptionIndex = sampleDescriptionIndex;
    err = mp4_list_add(p, self->entryList);
    if (err)
        goto bail;
bail:
    return err;
}

int gq_stsc_mdat_moved(gq_Stsc *self, int mdatOffset, gq_Stsd *stsd, gq_Dref *dref, gq_Stco *stco)
{
    int err;
    u32 i;
    u32 entryCount;
    u32 savedDescIndex;
    u32 savedRefIndex;
    u32 savedSelfContained;
    err = 0;
    savedDescIndex = 0;
    savedRefIndex = 0;
    savedSelfContained = 0;
    entryCount = gq_entry_count(self);
    if (stco->offsets == 0)
        BAILWITHERROR(-8)
    if (entryCount != stco->entryCount)
        BAILWITHERROR(-8)
    for (i = 0; i < entryCount; i++) {
        gq_StscEntry *p;
        err = mp4_list_entry(self->entryList, i, (void **)&p);
        if (err)
            goto bail;
        if (p->sampleDescriptionIndex != savedDescIndex) {
            gq_SampleEntry *sampleEntry;
            gq_DataEntry *dataEntry;
            savedDescIndex = p->sampleDescriptionIndex;
            err = stsd->getEntry(stsd, p->sampleDescriptionIndex, &sampleEntry);
            if (err)
                goto bail;
            savedRefIndex = sampleEntry->dataReferenceIndex;
            err = dref->getEntry(dref, savedRefIndex, &dataEntry);
            if (err)
                goto bail;
            savedSelfContained = (dataEntry->flags & 1);
        }
        if (savedSelfContained)
            stco->offsets[i] += mdatOffset;
    }
bail:
    return err;
}

int gq_stsc_lookup_sample(gq_Atom *s, u32 sampleNumber, u32 *outChunkNumber, u32 *outSampleDescriptionIndex,
                          u32 *outFirstSampleNumberInChunk)
{
    int err;
    u32 i;
    u32 entryCount;
    gq_StscEntry *p;
    u32 firstChunkInRun;
    u32 firstSampleThisChunkRun;
    gq_Stsc *self = (gq_Stsc *)s;
    if ((self == 0) || (sampleNumber == 0) || (outChunkNumber == 0))
        BAILWITHERROR(-2)
    err = 0;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;
    if (self->foundEntryFirstSampleNumber && (self->foundEntryFirstSampleNumber < sampleNumber)) {
        firstSampleThisChunkRun = self->foundEntryFirstSampleNumber;
        i = self->foundEntryNumber;
    } else {
        firstSampleThisChunkRun = 1;
        i = 0;
    }
    *outChunkNumber = 0;
    *outSampleDescriptionIndex = 0;
    for (; i < entryCount; i++) {
        err = mp4_list_entry(self->entryList, i, (void **)&p);
        if (err)
            goto bail;
        firstChunkInRun = p->firstChunk;
        if (i == entryCount - 1) {
            u32 sampleOffsetInThisChunk;
            sampleOffsetInThisChunk = (sampleNumber - firstSampleThisChunkRun);
            *outChunkNumber = firstChunkInRun + (sampleOffsetInThisChunk / p->samplesPerChunk);
            *outSampleDescriptionIndex = p->sampleDescriptionIndex;
            *outFirstSampleNumberInChunk = ((*outChunkNumber - firstChunkInRun) * p->samplesPerChunk) + firstSampleThisChunkRun;
            self->foundEntryNumber = i;
        } else {
            u32 nextChunk;
            u32 samplesThisChunkRun;
            gq_StscEntry *nextEntryP;
            err = mp4_list_entry(self->entryList, i + 1, (void **)&nextEntryP);
            if (err)
                goto bail;
            nextChunk = nextEntryP->firstChunk;
            samplesThisChunkRun = (nextChunk - firstChunkInRun) * p->samplesPerChunk;
            if (sampleNumber <= (firstSampleThisChunkRun + samplesThisChunkRun)) {
                u32 sampleOffsetInThisChunk;
                sampleOffsetInThisChunk = (sampleNumber - firstSampleThisChunkRun);
                *outChunkNumber = firstChunkInRun + (sampleOffsetInThisChunk / p->samplesPerChunk);
                *outSampleDescriptionIndex = p->sampleDescriptionIndex;
                *outFirstSampleNumberInChunk = ((*outChunkNumber - firstChunkInRun) * p->samplesPerChunk) + firstSampleThisChunkRun;
                self->foundEntryNumber = i;
                break;
            } else {
                firstSampleThisChunkRun += samplesThisChunkRun;
            }
        }
    }
    self->foundEntryFirstSampleNumber = firstSampleThisChunkRun;
bail:
    return err;
}

#define PUT32_V(v) \
    if (self->bytes_written + 4 > self->size) \
        BAILWITHERROR(-4) \
    *buffer++ = (v) >> 24; \
    *buffer++ = (v) >> 16; \
    *buffer++ = (v) >> 8; \
    *buffer++ = (v); \
    self->bytes_written += 4

int gq_stsc_serialize(gq_Atom *s, char *buffer)
{
    int err;
    u32 i;
    u32 entryCount;
    gq_Stsc *self = (gq_Stsc *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    entryCount = gq_entry_count(self);
    PUT32_V(entryCount);
    for (i = 0; i < entryCount; i++) {
        gq_StscEntry *p;
        err = mp4_list_entry(self->entryList, i, (void **)&p);
        if (err)
            goto bail;
        PUT32_V(p->firstChunk);
        PUT32_V(p->samplesPerChunk);
        PUT32_V(p->sampleDescriptionIndex);
    }
bail:
    return err;
}

int gq_stsc_calc_size(gq_Atom *s)
{
    int err;
    gq_Stsc *self = (gq_Stsc *)s;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    self->size += 4 + (12 * gq_entry_count(self));
bail:
    return err;
}

#define GET32_V(dst) \
    { \
        u8 *d_ = (u8 *)&dst; \
        d_[0] = is->ptr[3]; \
        d_[1] = is->ptr[2]; \
        d_[2] = is->ptr[1]; \
        d_[3] = is->ptr[0]; \
    } \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4;

int gq_stsc_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 i;
    u32 entryCount;
    gq_Stsc *self = (gq_Stsc *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32_V(entryCount)
    for (i = 0; i < entryCount; i++) {
        u32 firstChunk;
        u32 samplesPerChunk;
        u32 sampleDescriptionIndex;
        GET32_V(firstChunk)
        GET32_V(samplesPerChunk)
        GET32_V(sampleDescriptionIndex)
        err = gq_stsc_set_entry(self, firstChunk, samplesPerChunk, sampleDescriptionIndex);
        if (err)
            goto bail;
    }
bail:
    return err;
}
