/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls */
typedef unsigned u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef u32 __attribute__((may_alias)) gq_au32;

#define BAILWITHERROR(v) { err = (v); goto bail; }

struct gq_Stream {
    u32 available;
    u32 available_hi;
    char pad8[36];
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
    unsigned long degradationPriorityLength;
    unsigned long AUSeqNumLength;
    unsigned long packetSeqNumLength;
    u32 timeScale;
    u32 AUDuration;
    u32 CUDuration;
    u64 startDTS;
    u64 startCTS;
    void *extensionDescriptors;
};

extern const char s_082bc1c8[] __asm__("s_082bc1c8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_encode_base_desc(gq_Desc *d, char *buf) __asm__("FUN_0813e660");

int gq_sl_set_settings(gq_SlConfig *config, gq_SlSettings *settings) __asm__("FUN_0821db80");
int mp4_create_sl_config(u32 tag, u32 size, u32 bytesRead, gq_Desc **outDesc) __asm__("FUN_0821dc40");
int gq_sl_calc_size(gq_Desc *s) __asm__("FUN_0821dcc0");
int gq_sl_serialize(gq_Desc *s, char *buffer) __asm__("FUN_0821dd40");
int gq_sl_read(gq_Desc *s, gq_Stream *is) __asm__("FUN_0821dfa0");
void gq_sl_destroy(gq_Desc *s) __asm__("FUN_0821e2c0");

#define PUT8(member) \
    if ((self->bytes_written + 1) > self->size) \
        BAILWITHERROR(-4) \
    *(u8 *)buffer = (u8)self->member; \
    buffer += 1; \
    self->bytes_written += 1

#define PUT8_V(var) \
    if ((self->bytes_written + 1) > self->size) \
        BAILWITHERROR(-4) \
    *(u8 *)buffer = (u8)(var); \
    buffer += 1; \
    self->bytes_written += 1

#define PUT16(member) \
    if ((self->bytes_written + 2) > self->size) \
        BAILWITHERROR(-4) \
    *(u8 *)buffer = (u8)((self->member >> 8) & 0xff); \
    buffer += 1; \
    *(u8 *)buffer = (u8)(self->member & 0xff); \
    buffer += 1; \
    self->bytes_written += 2

#define PUT16_V(var) \
    if ((self->bytes_written + 2) > self->size) \
        BAILWITHERROR(-4) \
    *(u8 *)buffer = (u8)(((var) >> 8) & 0xff); \
    buffer += 1; \
    *(u8 *)buffer = (u8)((var) & 0xff); \
    buffer += 1; \
    self->bytes_written += 2

#define PUT32(member) \
    if ((self->bytes_written + 4) > self->size) \
        BAILWITHERROR(-4) \
    *(u8 *)buffer = (u8)((self->member >> 24) & 0xff); \
    buffer += 1; \
    *(u8 *)buffer = (u8)((self->member >> 16) & 0xff); \
    buffer += 1; \
    *(u8 *)buffer = (u8)((self->member >> 8) & 0xff); \
    buffer += 1; \
    *(u8 *)buffer = (u8)(self->member & 0xff); \
    buffer += 1; \
    self->bytes_written += 4

#define MAKEFLAG(member, bit) \
    if (self->member) \
        flags |= (1 << (bit))

int gq_sl_serialize(gq_Desc *s, char *buffer)
{
    u32 flags;
    int err;
    gq_SlConfig *self = (gq_SlConfig *)s;
    err = 0;
    err = mp4_encode_base_desc(s, buffer);
    if (err)
        goto bail;
    buffer += 5;
    PUT8(predefined);
    if (self->predefined == 0) {
        u32 lengths;
        flags = 0;
        MAKEFLAG(useAccessUnitStartFlag, 7);
        MAKEFLAG(useAccessUnitEndFlag, 6);
        MAKEFLAG(useRandomAccessPointFlag, 5);
        MAKEFLAG(useRandomAccessUnitsOnlyFlag, 4);
        MAKEFLAG(usePaddingFlag, 3);
        MAKEFLAG(useTimestampsFlag, 2);
        MAKEFLAG(useIdleFlag, 1);
        MAKEFLAG(durationFlag, 0);
        PUT8_V(flags);
        PUT32(timestampResolution);
        PUT32(OCRResolution);
        PUT8(timestampLength);
        PUT8(OCRLength);
        PUT8(AULength);
        PUT8(instantBitrateLength);
        lengths = self->degradationPriorityLength << 12;
        lengths |= self->AUSeqNumLength << 7;
        lengths |= self->packetSeqNumLength << 2;
        lengths |= 3;
        PUT16_V(lengths);
    }
    if (self->durationFlag) {
        PUT32(timeScale);
        PUT16(AUDuration);
        PUT16(CUDuration);
    }
    if (self->useTimestampsFlag == 0) {
        err = -1000;
    }
bail:
    return err;
}
