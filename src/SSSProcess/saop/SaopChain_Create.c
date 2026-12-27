/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

enum SaopLayout {
    SAOP_LAYOUT_SAMPLE,
    SAOP_LAYOUT_FRAME,
    SAOP_LAYOUT_UNKNOWN,
};

struct SaopCcConfig {
    int f0;
    unsigned int f4;
    unsigned int f8;
    int f12;
    unsigned int f16;
    int f20[4];
    void *getTickCount;
    void *diffTickCounts;
    long long resolution;
    unsigned int f52;
};

struct SaopCcChannel {
    unsigned int f0;
    unsigned int f4;
    unsigned int f8;
    int f12;
    int f16;
    void *f20;
    int f24;
    int f28;
    unsigned int f32;
    int f36;
    int f40;
};

int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strcmp(const char *a, const char *b);
int strtoi(const char *s, int len, int *value);
int PaCo_Init(void **paco, unsigned int frames, unsigned int channels, int (*fn)(void *buffer, struct SaopSampleSource *source), void *arg);
int StarRec_CC_ControlConfig_Normal(struct SaopCcConfig *config);
int StarRec_CC_ChannelConfig_Normal(struct SaopCcChannel *config);
int StarRec_CC_ChannelAdd(void *cc, void **input, struct SaopCcChannel *config);
int StarRec_CC_Init(void **cc, struct SaopCcConfig *config);
int StarRec_CC_Start(void *cc);
long long StarRec_PAL_TimerGetTickResolution(void);
int StarRec_PAL_TimerGetTickCount();
int StarRec_PAL_TimerDiffTickCounts();
int SaopFormat_Create(struct SaopFormat **format) __asm__("FUN_08091e38");
int SaopDevice_GetChannelIds(struct SaopDevice *dev, int **ids) __asm__("FUN_08092624");

static inline int SaopChain_InitFormat(struct SaopChain *chain, struct SaopConfigData *data)
{
    int err = 0;
    int type = 2;
    unsigned int channels = 0;
    enum SaopLayout layout = SAOP_LAYOUT_UNKNOWN;
    unsigned int sampleRate = 0;
    unsigned int outRate = 0;
    unsigned int frames;

    if (chain == 0)
        err = 3;
    else if (data == 0)
        err = 1;
    else if (chain->format == 0)
        err = 7;
    else if (SaopChain_ParseFormat(chain, data->f8, &type, &channels, (int *)&layout, &sampleRate, &outRate, 0, 0, 0, 0) != 0)
        err = 7;
    else {
        frames = data->f0;
        if (SaopFormat_Set(chain->format, type, channels, layout, sampleRate, outRate, frames) != 0)
            err = 7;
    }
    return err;
}

static inline int SaopChain_InitPaCo(struct SaopChain *chain, struct SaopAmxChannel *channel)
{
    int err = 0;
    unsigned int frames = 0;

    if (chain == 0)
        err = 3;
    else if (channel == 0)
        err = 1;
    else if (chain->format == 0)
        err = 7;
    else if (SaopFormat_Get(chain->format, 0, 0, 0, 0, 0, &frames) != 0)
        err = 7;
    else if (PaCo_Init(&chain->paco, frames, chain->channels, Saop_ReleaseAmxBufferCallBack, channel) != 0)
        err = 7;
    return err;
}

static inline int SaopChain_InitDevices(struct SaopChain *chain, struct SaopConfigData *data, struct SaopDbgInfo *dbg)
{
    unsigned int i;
    unsigned int size;
    int err = 0;
    unsigned int len = 0;
    const char *field = 0;
    int type = 2;
    char *name = 0;
    unsigned int channels = 0;
    int layout = 2;
    unsigned int sampleRate = 0;
    unsigned int outRate = 0;
    unsigned int frames = 0;
    int mode = 2;
    unsigned int buffers = 0;
    unsigned int latency = 0;

    if (chain == 0)
        err = 3;
    else if (data == 0)
        err = 1;
    else {
        chain->devices = internStarRec_PAL_calloc(chain->deviceCnt, sizeof(*chain->devices));
        if (chain->devices == 0)
            err = 2;
        else {
            size = StarRec_PAL_strlen(data->f20);
            for (i = 0; i < chain->deviceCnt && err == 0; i++) {
                if (SaopFieldGet(data->f20, size, i, &field, &len) != 0)
                    err = 7;
                else {
                    name = internStarRec_PAL_calloc(len + 1, 1);
                    if (name == 0)
                        err = 2;
                    else {
                        StarRec_PAL_memcpy(name, field, len);
                        name[len] = 0;
                        if (SaopChain_ParseFormat(chain, data->values[i], &type, &channels, &layout, &sampleRate, &outRate, &frames, &mode, &buffers, &latency) != 0)
                            err = 7;
                        else if (SaopDevice_Create(&chain->devices[i], dbg, type, name, channels, layout, sampleRate, outRate, frames, mode, buffers, latency) != 0)
                            err = 7;
                        else if (SaopDevice_SetEndCb(chain->devices[i], SaopChain_OutputCallBack, chain) != 0)
                            err = 7;
                    }
                }
                if (name != 0) {
                    internStarRec_PAL_free(name);
                    name = 0;
                }
                field = 0;
                len = 0;
            }
        }
    }
    return err;
}

static inline int SaopChain_BindChannels(struct SaopChain *chain, struct SaopConfigData *data)
{
    int err = 0;
    int type = 2;
    char *name = 0;
    unsigned int channel = 0;
    int devType = 2;
    const char *devName = 0;
    unsigned int i;
    int id;
    int found = 0;
    unsigned int j;

    if (chain == 0)
        err = 3;
    else if (data == 0)
        err = 1;
    else {
        for (i = 0; i < chain->channels && err == 0; i++) {
            if (data->names[i] != 0) {
                if (SaopChain_ParseDevice(chain, data->names[i], &type, &name, &channel, 0, 0, 0) != 0)
                    err = 7;
                else {
                    id = i + 1;
                    for (j = 0; j < chain->deviceCnt && !found && err == 0; j++) {
                        if (SaopDevice_GetName(chain->devices[j], (int)&devType, &devName) != 0)
                            err = 7;
                        else if (devType == type && StarRec_PAL_strcmp(devName, name) == 0) {
                            found = 1;
                            if (SaopDevice_SetChannelId(chain->devices[j], id, channel) != 0)
                                err = 7;
                            else if (SaopDevice_SetDataCb(chain->devices[j], id, Saop_ReleaseSamplesCallBack, chain->paco) != 0)
                                err = 7;
                        }
                        devType = 2;
                        devName = 0;
                    }
                    if (found == 0)
                        err = 7;
                    if (name != 0) {
                        internStarRec_PAL_free(name);
                        name = 0;
                    }
                }
                type = 2;
                name = 0;
                channel = 0;
            }
            found = 0;
        }
    }
    return err;
}

static inline int SaopChain_ParseConverter(const char *str, unsigned int *a, unsigned int *b, unsigned int *c)
{
    int err = 0;
    unsigned int cnt = 0;
    const char *field = 0;
    unsigned int len = 0;
    unsigned int i;
    unsigned int size;

    if (str == 0)
        err = 1;
    else {
        size = StarRec_PAL_strlen(str);
        if (SaopFieldCount(str, size, &cnt) != 0)
            err = 7;
        else if (cnt != 3)
            err = 7;
        else {
            for (i = 0; i < cnt && err == 0; i++) {
                if (SaopFieldGet(str, size, i, &field, &len) != 0)
                    err = 7;
                else {
                    switch (i) {
                    case 0:
                        if (a != 0) {
                            if (strtoi(field, len, (int *)a) != 1) {
                                err = 7;
                                *a = 0;
                            } else if (*a > 50000) {
                                err = 7;
                                *a = 0;
                            }
                        }
                        break;
                    case 1:
                        if (b != 0) {
                            if (strtoi(field, len, (int *)b) != 1) {
                                err = 7;
                                *b = 0;
                            } else if (*b > 2000) {
                                err = 7;
                                *b = 0;
                            }
                        }
                        break;
                    case 2:
                        if (c != 0) {
                            if (strtoi(field, len, (int *)c) != 1) {
                                err = 7;
                                *c = 0;
                            } else if (*c > 1) {
                                err = 7;
                                *c = 0;
                            }
                        }
                        break;
                    default:
                        err = 7;
                        break;
                    }
                }
                field = 0;
                len = 0;
            }
        }
    }
    return err;
}

static inline int SaopChain_FindInput(struct SaopChain *chain, unsigned int *keys, unsigned int key, unsigned int index, void **input)
{
    int err = 0;
    unsigned int i;

    if (chain == 0)
        err = 3;
    else if (keys == 0 || *input != 0)
        err = 1;
    else if (chain->inputs == 0)
        err = 7;
    else if (key != 0) {
        for (i = 0; i < chain->channels && *input == 0 && err == 0; i++) {
            if (chain->inputs[i] != 0 && key == keys[i])
                *input = chain->inputs[i];
        }
        if (*input == 0)
            keys[index] = key;
    }
    return err;
}

static inline int SaopChain_InitConverter(struct SaopChain *chain, struct SaopConfigData *data)
{
    int err = 0;
    unsigned int sampleRate = 0;
    unsigned int outRate = 0;
    unsigned int channels = 0;
    unsigned int devRate = 0;
    unsigned int devOutRate = 0;
    int latency = 0;
    unsigned int a = 0;
    unsigned int b = 0;
    unsigned int c = 0;
    int *ids = 0;
    unsigned int frames = 0;
    unsigned int key = 0;
    unsigned int i;
    unsigned int j;
    int (*fn)(void) = 0;
    unsigned int *keys = 0;
    void *input = 0;
    struct SaopCcConfig config;
    struct SaopCcChannel channel;

    if (chain == 0)
        err = 3;
    else if (data == 0)
        err = 1;
    else if ((chain->inputs = internStarRec_PAL_calloc(chain->channels, 4)) == 0)
        err = 2;
    else if ((keys = internStarRec_PAL_calloc(chain->channels, 4)) == 0)
        err = 2;
    else if (SaopFormat_Get(chain->format, 0, 0, 0, &sampleRate, &outRate, 0) != 0)
        err = 7;
    else if (SaopChain_ParseConverter(data->f28, &a, &b, &c) != 0)
        err = 7;
    else if (StarRec_CC_ControlConfig_Normal(&config) != 0)
        err = 7;
    else {
        config.f0 = 1;
        config.f4 = sampleRate;
        config.f8 = a;
        config.f16 = b;
        config.getTickCount = StarRec_PAL_TimerGetTickCount;
        config.diffTickCounts = StarRec_PAL_TimerDiffTickCounts;
        config.resolution = StarRec_PAL_TimerGetTickResolution();
        config.f52 = c;
        if (StarRec_CC_Init(&chain->cc, &config) != 0)
            err = 7;
        else {
            for (i = 0; i < chain->deviceCnt && err == 0; i++) {
                if (SaopDevice_GetFormat(chain->devices[i], 0, &channels, 0, &devRate, &devOutRate, 0, &latency) != 0)
                    err = 7;
                else if (SaopDevice_GetChannelIds(chain->devices[i], &ids) != 0)
                    err = 7;
                else {
                    for (j = 0; j < channels && err == 0; j++) {
                        if (ids[j] != 0) {
                            if (SaopChain_ParseDevice(chain, data->names[ids[j] - 1], 0, 0, 0, &frames, &key,
                                                      (void **)&fn) != 0)
                                err = 7;
                            else if (SaopChain_FindInput(chain, keys, key, ids[j] - 1, &input) != 0)
                                err = 7;
                            else if (StarRec_CC_ChannelConfig_Normal(&channel) != 0)
                                err = 7;
                            else {
                                channel.f0 = devRate;
                                channel.f4 = outRate;
                                channel.f8 = devOutRate;
                                channel.f16 = key == 0;
                                channel.f20 = input;
                                channel.f24 = latency;
                                channel.f32 = frames;
                                channel.f40 = fn();
                                if (StarRec_CC_ChannelAdd(chain->cc, &chain->inputs[ids[j] - 1], &channel) != 0)
                                    err = 7;
                            }
                        }
                        key = 0;
                        frames = 0;
                        input = 0;
                    }
                }
                ids = 0;
                channels = 0;
                devRate = 0;
                devOutRate = 0;
                latency = 0;
            }
        }
        if (err == 0) {
            if (StarRec_CC_Start(chain->cc) != 0)
                err = 7;
        }
    }
    if (keys != 0)
        internStarRec_PAL_free(keys);
    return err;
}

static inline int SaopChain_InitLatency(struct SaopChain *chain)
{
    int err = 0;
    unsigned int sampleRate = 0;
    double time;
    unsigned int outRate = 0;
    unsigned int devRate = 0;
    unsigned int devOutRate = 0;
    int latency = 0;
    double max = 0;
    unsigned int i;

    if (chain == 0)
        err = 3;
    else if (SaopFormat_Get(chain->format, 0, 0, 0, &sampleRate, &outRate, 0) != 0)
        err = 7;
    else {
        for (i = 0; i < chain->deviceCnt && err == 0; i++) {
            if (SaopDevice_GetFormat(chain->devices[i], 0, 0, 0, &devRate, &devOutRate, 0, &latency) != 0)
                err = 7;
            else {
                time = (double)devRate * (double)(unsigned int)latency / ((double)devOutRate / 1000.0);
                if (time > max)
                    max = time;
            }
            devRate = 0;
            devOutRate = 0;
            latency = 0;
        }
        chain->f16 = (unsigned int)((double)outRate / 1000.0 * max / (double)sampleRate) + 1;
    }
    return err;
}

int SaopChain_Create(struct SaopChain **out, void *cdispatcher, void *dbg, void *matrix, struct SaopAmxChannel *channel,
                     const char *section, struct SaopConfigData *data)
{
    int ret = 0;
    struct SaopChain *chain = 0;

    if (out == 0 || *out != 0 || cdispatcher == 0 || matrix == 0 || channel == 0 || section == 0 || data == 0)
        ret = 1;
    else {
        chain = internStarRec_PAL_calloc(1, sizeof(*chain));
        if (chain == 0)
            ret = 2;
        else if (StarRec_PAL_MutexInit(&chain->mutex) != 0)
            ret = 7;
        else if (dynstring_init(&chain->name) != 0)
            ret = 7;
        else if (dynstring_append(chain->name, section) != 0)
            ret = 7;
        else {
            chain->deviceCnt = data->valueCnt;
            if (chain->deviceCnt != 0) {
                chain->channels = data->nameCnt;
                chain->outputs = matrix;
                if (SaopFormat_Create(&chain->format) != 0)
                    ret = 7;
                else if (SaopChain_InitFormat(chain, data) != 0)
                    ret = 7;
                else if (SaopChain_InitPaCo(chain, channel) != 0)
                    ret = 7;
                else if (SaopChain_InitDevices(chain, data, dbg) != 0)
                    ret = 7;
                else if (SaopChain_BindChannels(chain, data) != 0)
                    ret = 7;
                else if (SaopChain_InitConverter(chain, data) != 0)
                    ret = 7;
                else if (SaopChain_InitLatency(chain) != 0)
                    ret = 7;
            }
        }
        if (ret == 0 && chain != 0) {
            chain->cdispatcher = cdispatcher;
            chain->dbg = dbg;
            chain->f20 = 0;
            chain->endPending = 0;
            *out = chain;
            chain->started = 0;
            chain = 0;
        }
        if (chain != 0)
            SaopChain_Free(&chain);
    }
    return ret;
}
