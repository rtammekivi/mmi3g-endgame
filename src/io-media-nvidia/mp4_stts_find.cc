/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

int gq_stts_find_samples(gq_Atom *s, u64 desiredTime, s64 *outPriorSample, s64 *outExactSample, s64 *outNextSample,
                         u32 *outSampleNumber, s32 *outSampleDuration)
{
    int err;
    u32 entryCount;
    u32 i;

    gq_SttsEntry *pe;
    u64 entryTime;
    u32 sampleNumber;
    int foundSample;

    gq_Stts *self = (gq_Stts *)s;
    if (self == 0)
        BAILWITHERROR(-2)
    err = 0;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;
    entryTime = 0;
    *outPriorSample = -1;
    *outExactSample = -1;
    *outNextSample = -1;
    *outSampleNumber = 0;
    sampleNumber = 1;
    foundSample = 0;

    for (i = 0; i < entryCount; i++) {
        s64 entryDuration;
        s64 finalTime;
        err = mp4_list_entry(self->entryList, i, (void **)&pe);
        if (err)
            goto bail;
        entryDuration = pe->sampleDuration * pe->sampleCount;
        finalTime = entryTime + entryDuration;

        if (entryTime == desiredTime) {
            *outExactSample = entryTime;
            *outSampleNumber = sampleNumber;
            *outSampleDuration = pe->sampleDuration;
            foundSample = 1;
            if (entryTime + pe->sampleDuration <= finalTime) {
                *outNextSample = entryTime + pe->sampleDuration;
                break;
            }
        } else if (entryTime < desiredTime) {
            *outPriorSample = entryTime;
        } else if (entryTime > desiredTime) {
            *outNextSample = entryTime;
            break;
        }
        if (finalTime < desiredTime) {
            *outPriorSample = finalTime;
        } else if (finalTime == desiredTime) {
            *outPriorSample = finalTime - pe->sampleDuration;
            *outExactSample = finalTime;
            *outSampleNumber = sampleNumber + pe->sampleCount;
            *outSampleDuration = pe->sampleDuration;
            foundSample = 1;
        } else if (finalTime > desiredTime) {
            u32 bestSample;
            s64 nextTime;
            s64 timeDifference;
            timeDifference = desiredTime - entryTime;
            bestSample = (u32)(timeDifference / pe->sampleDuration);
            if (foundSample == 0) {
                *outSampleNumber = sampleNumber + bestSample;
                *outSampleDuration = pe->sampleDuration;
                *outPriorSample = entryTime + (bestSample * pe->sampleDuration);
                foundSample = 1;
            }
            nextTime = entryTime + (bestSample * pe->sampleDuration) + pe->sampleDuration;
            if (nextTime <= finalTime) {
                *outNextSample = nextTime;
                break;
            }
        }
        entryTime += entryDuration;
        sampleNumber += pe->sampleCount;
    }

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

int gq_stts_serialize(gq_Atom *s, char *buffer)
{
    int err;
    u32 i;
    gq_SttsEntry *pe;
    u32 entryCount;
    gq_Stts *self = (gq_Stts *)s;
    err = 0;
    err = mp4_serialize_full_fields(s, buffer);
    if (err)
        goto bail;
    buffer += self->bytes_written;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;
    PUT32_V(entryCount);
    for (i = 0; i < entryCount; i++) {
        err = mp4_list_entry(self->entryList, i, (void **)&pe);
        if (err)
            goto bail;
        PUT32_V(pe->sampleCount);
        PUT32_V(pe->sampleDuration);
    }
bail:
    return err;
}
