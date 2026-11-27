/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-optimize-sibling-calls -fno-strict-aliasing */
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

int gq_sl_get_settings(gq_SlConfig *config, gq_SlSettings *outSettings) __asm__("FUN_0821dac0");
int gq_sl_get_settings(gq_SlConfig *config, gq_SlSettings *outSettings)
{
    int err = 0;
    gq_SlConfig *slconfig = config;
    if ((outSettings == 0) || (config == 0))
        BAILWITHERROR(-2)
    outSettings->predefined = slconfig->predefined;
    outSettings->useAccessUnitStartFlag = slconfig->useAccessUnitStartFlag;
    outSettings->useAccessUnitEndFlag = slconfig->useAccessUnitEndFlag;
    outSettings->useRandomAccessPointFlag = slconfig->useRandomAccessPointFlag;
    outSettings->useRandomAccessUnitsOnlyFlag = slconfig->useRandomAccessUnitsOnlyFlag;
    outSettings->usePaddingFlag = slconfig->usePaddingFlag;
    outSettings->useTimestampsFlag = slconfig->useTimestampsFlag;
    outSettings->useIdleFlag = slconfig->useIdleFlag;
    outSettings->durationFlag = slconfig->durationFlag;
    outSettings->timestampResolution = slconfig->timestampResolution;
    outSettings->OCRResolution = slconfig->OCRResolution;
    outSettings->timestampLength = slconfig->timestampLength;
    outSettings->OCRLength = slconfig->OCRLength;
    outSettings->AULength = slconfig->AULength;
    outSettings->instantBitrateLength = slconfig->instantBitrateLength;
    outSettings->degradationPriorityLength = slconfig->degradationPriorityLength;
    outSettings->AUSeqNumLength = slconfig->AUSeqNumLength;
    outSettings->packetSeqNumLength = slconfig->packetSeqNumLength;
    outSettings->timeScale = slconfig->timeScale;
    outSettings->AUDuration = slconfig->AUDuration;
    outSettings->CUDuration = slconfig->CUDuration;
    outSettings->startDTS = slconfig->startDTS;
    outSettings->startCTS = slconfig->startCTS;
bail:
    return err;
}

int gq_sl_set_settings(gq_SlConfig *config, gq_SlSettings *settings)
{
    int err = 0;
    gq_SlConfig *slconfig = config;
    if ((settings == 0) || (config == 0))
        BAILWITHERROR(-2)
    slconfig->predefined = settings->predefined;
    slconfig->useAccessUnitStartFlag = settings->useAccessUnitStartFlag;
    slconfig->useAccessUnitEndFlag = settings->useAccessUnitEndFlag;
    slconfig->useRandomAccessPointFlag = settings->useRandomAccessPointFlag;
    slconfig->useRandomAccessUnitsOnlyFlag = settings->useRandomAccessUnitsOnlyFlag;
    slconfig->usePaddingFlag = settings->usePaddingFlag;
    slconfig->useTimestampsFlag = settings->useTimestampsFlag;
    slconfig->useIdleFlag = settings->useIdleFlag;
    slconfig->durationFlag = settings->durationFlag;
    slconfig->timestampResolution = settings->timestampResolution;
    slconfig->OCRResolution = settings->OCRResolution;
    slconfig->timestampLength = settings->timestampLength;
    slconfig->OCRLength = settings->OCRLength;
    slconfig->AULength = settings->AULength;
    slconfig->instantBitrateLength = settings->instantBitrateLength;
    slconfig->degradationPriorityLength = settings->degradationPriorityLength;
    slconfig->AUSeqNumLength = settings->AUSeqNumLength;
    slconfig->packetSeqNumLength = settings->packetSeqNumLength;
    slconfig->timeScale = settings->timeScale;
    slconfig->AUDuration = settings->AUDuration;
    slconfig->CUDuration = settings->CUDuration;
    slconfig->startDTS = settings->startDTS;
    slconfig->startCTS = settings->startCTS;
bail:
    return err;
}

int mp4_create_sl_config(u32 tag, u32 size, u32 bytesRead, gq_Desc **outDesc)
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

int gq_sl_calc_size(gq_Desc *s)
{
    int err;
    gq_SlConfig *self = (gq_SlConfig *)s;
    err = 0;
    if (s == 0)
        BAILWITHERROR(-2)
    self->size = 5;
    self->size += 1;
    if (self->predefined == 0) {
        self->size += 15;
    }
    if (self->durationFlag)
        self->size += 8;
    if (self->useTimestampsFlag == 0) {
        u32 tslen = self->timestampLength * 2;
        u32 tsbytes = tslen / 8;
        if (tslen & 0x7F)
            tsbytes += 1;
        self->size += tsbytes;
    }
bail:
    return err;
}
