/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef u32 __attribute__((may_alias)) gq_au32;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[28];
    int (*read_data)(gq_Stream *s, u32 n, char *out, const char *m);
    char *base;
    u32 ptr;
};


struct gq_Desc {
    u32 tag;
    u32 size;
    const char *name;
    u32 bytes_read;
    u32 bytes_written;
    int (*create_from)(gq_Desc *self, gq_Stream *is);
    int (*serialize)(gq_Desc *self, char *buffer);
    int (*calc_size)(gq_Desc *self);
    void (*destroy)(gq_Desc *self);
};

struct gq_SlSettings {
    u32 predefined;
    u32 useAccessUnitStartFlag;
    u32 useAccessUnitEndFlag;
    u32 useRandomAccessPointFlag;
    u32 useRandomAccessUnitsOnlyFlag;
    u32 usePaddingFlag;
    u32 useTimestampsFlag;
    u32 useIdleFlag;
    u32 durationFlag;
    u32 timestampResolution;
    u32 OCRResolution;
    u32 timestampLength;
    u32 OCRLength;
    u32 AULength;
    u32 instantBitrateLength;
    u32 degradationPriorityLength;
    u32 AUSeqNumLength;
    u32 packetSeqNumLength;
    u32 timeScale;
    u32 AUDuration;
    u32 CUDuration;
    u64 startDTS;
    u64 startCTS;
};

struct gq_SlConfig : gq_Desc {
    u32 predefined;
    u32 useAccessUnitStartFlag;
    u32 useAccessUnitEndFlag;
    u32 useRandomAccessPointFlag;
    u32 useRandomAccessUnitsOnlyFlag;
    u32 usePaddingFlag;
    u32 useTimestampsFlag;
    u32 useIdleFlag;
    u32 durationFlag;
    u32 timestampResolution;
    u32 OCRResolution;
    u32 timestampLength;
    u32 OCRLength;
    u32 AULength;
    u32 instantBitrateLength;
    u32 degradationPriorityLength;
    u32 AUSeqNumLength;
    u32 packetSeqNumLength;
    u32 timeScale;
    u32 AUDuration;
    u32 CUDuration;
    u64 startDTS;
    u64 startCTS;
    void *extensionDescriptors;
};

extern const char s_082bc1e0[] __asm__("s_082bc1e0");

int gq_sl_read(gq_Desc *s, gq_Stream *is) __asm__("FUN_0821dfa0");

#define GET8(member) \
    ((u8 *)&self->member)[0] = ((u8 *)is->ptr)[0]; \
    is->ptr += 1; \
    is->available -= 1; \
    self->bytes_read += 1

#define GET8_V(var) \
    ((u8 *)&var)[0] = ((u8 *)is->ptr)[0]; \
    is->ptr += 1; \
    is->available -= 1; \
    self->bytes_read += 1

#define GET16(member) \
    ((u8 *)&self->member)[0] = ((u8 *)is->ptr)[1]; \
    ((u8 *)&self->member)[1] = ((u8 *)is->ptr)[0]; \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET16_V(var) \
    ((u8 *)&var)[0] = ((u8 *)is->ptr)[1]; \
    ((u8 *)&var)[1] = ((u8 *)is->ptr)[0]; \
    is->ptr += 2; \
    is->available -= 2; \
    self->bytes_read += 2

#define GET32(member) \
    ((u8 *)&self->member)[0] = ((u8 *)is->ptr)[3]; \
    ((u8 *)&self->member)[1] = ((u8 *)is->ptr)[2]; \
    ((u8 *)&self->member)[2] = ((u8 *)is->ptr)[1]; \
    ((u8 *)&self->member)[3] = ((u8 *)is->ptr)[0]; \
    is->ptr += 4; \
    is->available -= 4; \
    self->bytes_read += 4

static inline int gq_handle_predefined(gq_SlConfig *self)
{
    int err;
    err = 0;
    switch (self->predefined) {
    case 2:
        self->useTimestampsFlag = 1;
        break;
    default:
        BAILWITHERROR(-8)
    }
bail:
    return err;
}

#define SETFLAG(member, bit) \
    self->member = flags & (1 << (bit)) ? 1 : 0

int gq_sl_read(gq_Desc *s, gq_Stream *is)
{
    int err;
    u32 flags;
    gq_SlConfig *self = (gq_SlConfig *)s;
    err = 0;
    GET8(predefined);
    if (self->predefined) {
        err = gq_handle_predefined(self);
        if (err)
            { goto bail; }
    } else {
        u32 lengths;
        GET8_V(flags);
        SETFLAG(useAccessUnitStartFlag, 7);
        SETFLAG(useAccessUnitEndFlag, 6);
        SETFLAG(useRandomAccessPointFlag, 5);
        SETFLAG(useRandomAccessUnitsOnlyFlag, 4);
        SETFLAG(usePaddingFlag, 3);
        SETFLAG(useTimestampsFlag, 2);
        SETFLAG(useIdleFlag, 1);
        SETFLAG(durationFlag, 0);
        GET32(timestampResolution);
        GET32(OCRResolution);
        GET8(timestampLength);
        GET8(OCRLength);
        GET8(AULength);
        GET8(instantBitrateLength);
        GET16_V(lengths);
        self->AUSeqNumLength = (lengths >> 7) & 0x1F;
        self->packetSeqNumLength = (lengths >> 2) & 0x1F;
        self->degradationPriorityLength = lengths >> 12;
    }
    if (self->durationFlag) {
        GET32(timeScale);
        GET16(AUDuration);
        GET16(CUDuration);
    }
    if (self->useTimestampsFlag == 0) {
        u32 timestampLength;
        char timestamps[1024];
        timestampLength = 2 * self->timestampLength;
        if (timestampLength & 0x7)
            { timestampLength = 1 + timestampLength / 8; }
        else
            { timestampLength /= 8; }
        if (timestampLength > 1024) {
            BAILWITHERROR(-1000);
        } else {
            err = is->read_data(is, timestampLength, timestamps, s_082bc1e0);
            if (err)
                { goto bail; }
            self->bytes_read += timestampLength;
        }
    }
bail:
    return err;
}
