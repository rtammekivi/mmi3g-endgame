/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef long long s64;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream;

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

struct gq_SttsEntry {
    u32 sampleCount;
    s32 sampleDuration;
};

struct gq_Stts : gq_Atom {
    u32 version;
    u32 flags;
    int (*getTimeForSampleNumber)(gq_Atom *self, u32 sampleNumber, u64 *outSampleCTS, s32 *outSampleDuration);
    int (*findSamples)(gq_Atom *self, u64 desiredTime, s64 *outPriorSample, s64 *outExactSample, s64 *outNextSample,
                       u32 *outSampleNumber, s32 *outSampleDuration);
    int (*getTotalDuration)(gq_Stts *self, u32 *outDuration);
    int (*addSamples)(gq_Stts *self, u32 sampleCount, char **durationsH);
    void *entryList;
    void *currentEntry;
    void *foundEntry;
    u32 foundEntryNumber;
    u32 foundEntrySampleNumber;
    u64 foundEntryTime;
};

extern const char s_082bc12c[] __asm__("s_082bc12c");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");
int mp4_create_full_atom(gq_Atom *a) __asm__("FUN_081365c0");
int mp4_serialize_full_fields(gq_Atom *self, char *buffer) __asm__("FUN_081373a0");
int mp4_list_destroy(void *list) __asm__("FUN_08133840");
int mp4_list_entry(void *list, u32 index, void **out) __asm__("FUN_081338a0");
int mp4_list_create(void **out) __asm__("FUN_08133900");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");
int mp4_handle_size(char **h, u32 *out) __asm__("FUN_081348a0");

void gq_stts_destroy(gq_Atom *s) __asm__("FUN_0821a940");
int gq_stts_get_total_duration(gq_Stts *self, u32 *outDuration) __asm__("FUN_0821aa00");
int gq_stts_add_samples(gq_Stts *self, u32 sampleCount, char **durationsH) __asm__("FUN_0821aa80");
int gq_stts_get_time(gq_Atom *s, u32 sampleNumber, u64 *outSampleCTS, s32 *outSampleDuration) __asm__("FUN_0821ab20");
int gq_stts_find_samples(gq_Atom *s, u64 desiredTime, s64 *outPriorSample, s64 *outExactSample, s64 *outNextSample,
                         u32 *outSampleNumber, s32 *outSampleDuration) __asm__("FUN_0821ac60");
int gq_stts_serialize(gq_Atom *s, char *buffer) __asm__("FUN_0821aee0");
int gq_stts_calc_size(gq_Atom *s) __asm__("FUN_0821b000");
int gq_stts_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821b060");
int gq_stts_add_sample(gq_Stts *self, s32 duration) __asm__("FUN_0821b1c0");

int mp4_create_stts_atom(gq_Stts **outAtom) __asm__("FUN_0821a8a0");
int mp4_create_stts_atom(gq_Stts **outAtom)
{
    int err;
    gq_Stts *self;
    self = (gq_Stts *)mp4_calloc(sizeof(gq_Stts));
    if (self == 0)
        BAILWITHERROR(-3)
    err = mp4_create_full_atom(self);
    if (err)
        goto bail;
    err = mp4_list_create(&self->entryList);
    if (err)
        goto bail;
    self->type = 0x73747473;
    self->name = s_082bc12c;
    self->create_from = gq_stts_read;
    self->destroy = gq_stts_destroy;
    self->findSamples = gq_stts_find_samples;
    self->getTimeForSampleNumber = gq_stts_get_time;
    self->calc_size = gq_stts_calc_size;
    self->serialize = gq_stts_serialize;
    self->getTotalDuration = gq_stts_get_total_duration;
    self->addSamples = gq_stts_add_samples;
    *outAtom = self;
bail:
    return err;
}

void gq_stts_destroy(gq_Atom *s)
{
    int err;
    gq_Stts *self;
    err = 0;
    self = (gq_Stts *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    if (self->entryList) {
        u32 entryCount;
        u32 i;
        err = mp4_list_count(self->entryList, &entryCount);
        if (err)
            goto bail;
        for (i = 0; i < entryCount; i++) {
            gq_SttsEntry *pe;
            err = mp4_list_entry(self->entryList, i, (void **)&pe);
            if (err)
                goto bail;
            mp4_free(pe);
        }
        err = mp4_list_destroy(self->entryList);
        if (err)
            goto bail;
        self->entryList = 0;
    }
    if (self->super)
        self->super->destroy(s);
bail:
    return;
}

int gq_stts_get_total_duration(gq_Stts *self, u32 *outDuration)
{
    int err;
    u32 totalDuration;
    u32 entryCount;
    u32 i;
    err = 0;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;
    totalDuration = 0;
    for (i = 0; i < entryCount; i++) {
        gq_SttsEntry *pe;
        err = mp4_list_entry(self->entryList, i, (void **)&pe);
        if (err)
            goto bail;
        totalDuration += (pe->sampleCount * pe->sampleDuration);
    }
    *outDuration = totalDuration;
bail:
    return err;
}

int gq_stts_add_samples(gq_Stts *self, u32 sampleCount, char **durationsH)
{
    int err;
    u32 hasDurations;
    u32 *durations;
    u32 i;
    err = 0;
    durations = (u32 *)*durationsH;
    err = mp4_handle_size(durationsH, &hasDurations);
    if (err)
        goto bail;
    hasDurations = hasDurations > sizeof(u32) ? 1 : 0;
    for (i = 0; i < sampleCount; i++) {
        u32 duration;
        duration = hasDurations ? durations[i] : *durations;
        err = gq_stts_add_sample(self, duration);
        if (err)
            goto bail;
    }
    err = 0;
bail:
    return err;
}

int gq_stts_get_time(gq_Atom *s, u32 sampleNumber, u64 *outSampleCTS, s32 *outSampleDuration)
{
    int err;
    u32 i;
    gq_SttsEntry *pe;
    u64 entryTime;
    u32 entrySampleNumber;
    u64 sampleCTS;
    s32 sampleDuration;
    u32 entryCount;

    gq_Stts *self = (gq_Stts *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    err = 0;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;

    if (self->foundEntry && (self->foundEntrySampleNumber < sampleNumber)) {
        entryTime = self->foundEntryTime;
        entrySampleNumber = self->foundEntrySampleNumber;
        i = self->foundEntryNumber;
    } else {
        entryTime = 0;
        entrySampleNumber = 1;
        i = 0;
    }
    sampleCTS = (u64)-1;
    sampleDuration = 0;

    for (; i < entryCount; i++) {
        err = mp4_list_entry(self->entryList, i, (void **)&pe);
        if (err)
            goto bail;
        if ((entrySampleNumber + pe->sampleCount) > sampleNumber) {
            u64 sampleOffset;
            sampleOffset = sampleNumber - entrySampleNumber;
            sampleCTS = entryTime + ((sampleNumber - entrySampleNumber) * pe->sampleDuration);
            sampleDuration = pe->sampleDuration;
            break;
        } else {
            entrySampleNumber += pe->sampleCount;
            entryTime += (pe->sampleCount * pe->sampleDuration);
        }
    }
    if (outSampleCTS)
        *outSampleCTS = sampleCTS;
    if (outSampleDuration)
        *outSampleDuration = sampleDuration;
    self->foundEntry = pe;
    self->foundEntryTime = entryTime;
    self->foundEntrySampleNumber = entrySampleNumber;
    self->foundEntryNumber = i;
bail:
    return err;
}

