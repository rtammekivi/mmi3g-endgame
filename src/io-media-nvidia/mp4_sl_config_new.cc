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

extern const char s_082bc1c8[] __asm__("s_082bc1c8");

void *mp4_calloc(u32 n) __asm__("FUN_0816fee0");
int mp4_encode_base_desc(gq_Desc *d, char *buf) __asm__("FUN_0813e660");

int gq_sl_set_settings(gq_SlConfig *config, gq_SlSettings *settings) __asm__("FUN_0821db80");
int mp4_create_sl_config(u32 tag, u32 size, u32 bytesRead, gq_Desc **outDesc) __asm__("FUN_0821dc40");
int gq_sl_calc_size(gq_Desc *s) __asm__("FUN_0821dcc0");
int gq_sl_serialize(gq_Desc *s, char *buffer) __asm__("FUN_0821dd40");
int gq_sl_read(gq_Desc *s, gq_Stream *is) __asm__("FUN_0821dfa0");
void gq_sl_destroy(gq_Desc *s) __asm__("FUN_0821e2c0");

static inline int gq_create(u32 tag, u32 size, u32 bytesRead, gq_Desc **outDesc)
{
    int err;
    gq_SlConfig *self;
    err = 0;
    self = (gq_SlConfig *)mp4_calloc(sizeof(gq_SlConfig));
    if (self == 0)
        BAILWITHERROR(-3)
    self->tag = tag;
    self->size = size;
    self->name = s_082bc1c8;
    self->bytes_read = bytesRead;
    self->create_from = gq_sl_read;
    self->calc_size = gq_sl_calc_size;
    self->serialize = gq_sl_serialize;
    self->destroy = gq_sl_destroy;
    *outDesc = self;
bail:
    return err;
}
int gq_sl_new(gq_SlSettings *settings, gq_SlConfig **outSLConfig) __asm__("FUN_0821da00");
int gq_sl_new(gq_SlSettings *settings, gq_SlConfig **outSLConfig)
{
    int err;
    gq_Desc *desc;
    if ((settings == 0) || (outSLConfig == 0))
        BAILWITHERROR(-2)
    err = gq_create(6, 0, 0, &desc);
    if (err)
        goto bail;
    err = gq_sl_set_settings((gq_SlConfig *)desc, settings);
    if (err)
        goto bail;
    *outSLConfig = (gq_SlConfig *)desc;
bail:
    return err;
}
