/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
typedef unsigned u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef long long s64;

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

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_calc_full_size(gq_Atom *self) __asm__("FUN_08137520");
int mp4_list_add(void *item, void *list) __asm__("FUN_08133780");
int mp4_list_count(void *list, u32 *out) __asm__("FUN_08133960");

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

int gq_stts_calc_size(gq_Atom *s) __asm__("FUN_0821b000");
int gq_stts_calc_size(gq_Atom *s)
{
    int err;
    gq_Stts *self = (gq_Stts *)s;
    u32 entryCount;
    err = 0;
    err = mp4_calc_full_size(s);
    if (err)
        goto bail;
    err = mp4_list_count(self->entryList, &entryCount);
    if (err)
        goto bail;
    self->size += 4 + (8 * entryCount);
bail:
    return err;
}

int gq_stts_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is) __asm__("FUN_0821b060");
int gq_stts_read(gq_Atom *s, gq_Atom *proto, gq_Stream *is)
{
    int err;
    u32 i;
    u32 entryCount;
    gq_Stts *self = (gq_Stts *)s;
    err = -2;
    if (self == 0)
        goto bail;
    err = self->super->create_from(s, proto, is);
    if (err)
        goto bail;
    GET32_V(entryCount)
    for (i = 0; i < entryCount; i++) {
        u32 count;
        s32 duration;
        gq_SttsEntry *pe;
        pe = (gq_SttsEntry *)mp4_calloc(sizeof(gq_SttsEntry));
        if (pe == 0)
            BAILWITHERROR(-3)
        GET32_V(count)
        GET32_V(duration)
        if (duration < 0) {
            duration = ~duration;
            if (duration > 1000)
                duration = 1000;
        }
        pe->sampleCount = count;
        pe->sampleDuration = duration;
        err = mp4_list_add(pe, self->entryList);
        if (err)
            goto bail;
        self->currentEntry = pe;
    }
bail:
    return err;
}

int gq_stts_add_sample(gq_Stts *self, s32 duration) __asm__("FUN_0821b1c0");
int gq_stts_add_sample(gq_Stts *self, s32 duration)
{
    int err;
    gq_SttsEntry *current;
    err = 0;
    current = (gq_SttsEntry *)self->currentEntry;
    if ((current == 0) || (current->sampleDuration != duration)) {
        current = (gq_SttsEntry *)mp4_calloc(sizeof(gq_SttsEntry));
        if (current == 0)
            BAILWITHERROR(-3)
        current->sampleCount = 1;
        current->sampleDuration = duration;
        err = mp4_list_add(current, self->entryList);
        if (err)
            goto bail;
        self->currentEntry = current;
    } else {
        current->sampleCount++;
    }
bail:
    return err;
}
