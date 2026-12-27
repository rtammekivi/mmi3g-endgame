/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08158b38[], s_081592d8[], s_08159318[], s_0815931c[];

struct SAIPDevCBData;
struct SAIPDevData;

struct ChannelConfig {
    int frameSize;
    int sampleRate;
    int f8;
    int f12;
    int f16;
    int parent;
    int sampleSize;
    int f28;
    int f32;
    int f36;
    int f40;
};

int SAIPDevData_DevDataListFind(void *list, int type, const char *id, struct SAIPDevData **out) __asm__("FUN_080f8368");
int SAIPDevData_DevDataListGetBuffer(struct SAIPDevData *dev, struct SAIPDevCBData **cb) __asm__("FUN_080f8474");
int SAIPDevCBData_GetChannelCnt(struct SAIPDevCBData *d, unsigned int *v) __asm__("FUN_080f9062");
int SAIPDevCBData_GetDevType(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f8fa6");
int SAIPDevCBData_GetFrameSize(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f8ff8");
int SAIPDevCBData_GetSampleRate(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f90b2");
int SAIPDevCBData_GetSampleSize(struct SAIPDevCBData *d, int *v) __asm__("FUN_080f9396");
int SAIPDevCBData_AddSrc(struct SAIPDevCBData *d, void *src) __asm__("FUN_080f9278");
int SAIPSrc_SetF0(struct SAIPSrcData *d, int v) __asm__("FUN_0809aa7e");
int SAIPSrc_SetF4(struct SAIPSrcData *d, int v) __asm__("FUN_0809aac8");
int SAIPSrc_SetF20(struct SAIPSrcData *d, int v) __asm__("FUN_0809aba8");
int SAIPSrc_SetF8(struct SAIPSrcData *d, int v) __asm__("FUN_0809ab12");
int StarRec_CC_ChannelConfig_Normal(struct ChannelConfig *config);
int StarRec_CC_ChannelAdd(void *cc, int *channel, struct ChannelConfig *config);

static inline int SAIP_CreateSrcChannel(struct SAIPDevCBData *cb, unsigned short f8, int channelNo, int link, int f32,
                                        int (*mode)(void), struct Saip *saip, int *channelIds, int no, int type,
                                        struct SAIPSrcData **out)
{
    int ret;
    void *cc;
    void *name;
    int *channels;
    struct ChannelConfig config;
    int devType;
    int frameSize;
    int sampleRate;
    int sampleSize;
    int channel;
    int parent;
    int id;

    channels = channelIds;
    cc = saip->cc;
    name = saip->name;
    frameSize = 0;
    sampleRate = 0;
    sampleSize = 0;
    channel = 0;
    parent = 0;
    if (out == 0 || cb == 0 || cc == 0 || channels == 0 || mode == 0)
        ret = 4;
    else {
        ret = SAIPSrcData_Init(out, no, type, name);
        if (ret == 1) {
            if (StarRec_CC_ChannelConfig_Normal(&config) != 0)
                ret = 9;
            else {
                config.f8 = f8;
                config.f28 = 300;
                config.f32 = f32;
                config.f12 = 0;
                config.parent = parent;
                config.f40 = mode();
                if (SAIPDevCBData_GetDevType(cb, &devType) != 1)
                    ret = 3;
                else if (devType == 0)
                    config.f36 = 1;
                if (ret == 1) {
                    ret = SAIPDevCBData_GetFrameSize(cb, &frameSize);
                    if (ret == 1) {
                        config.frameSize = frameSize;
                        ret = SAIPDevCBData_GetSampleRate(cb, &sampleRate);
                        if (ret == 1) {
                            ret = SAIPDevCBData_GetSampleSize(cb, &sampleSize);
                            if (ret == 1) {
                                if (sampleSize > 0)
                                    config.sampleSize = sampleSize;
                                config.sampleRate = sampleRate;
                                ret = SAIPSrc_SetF8(*out, frameSize);
                                if (ret == 1) {
                                    if (link == 0)
                                        config.f16 = 1;
                                    else {
                                        config.f16 = 0;
                                        id = channels[link - 1];
                                        if (id != 0) {
                                            parent = id;
                                            config.parent = parent;
                                        }
                                    }
                                    if (ret == 1) {
                                        if (StarRec_CC_ChannelAdd(cc, &channel, &config) != 0)
                                            ret = 9;
                                        else {
                                            ret = SAIPSrc_SetF0(*out, channel);
                                            if (ret == 1)
                                                ret = SAIPSrc_SetF4(*out, channelNo);
                                            if (link != 0 && channels[link - 1] == 0)
                                                channels[link - 1] = channel;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int SAIP_InitDevice(struct Saip *saip, unsigned int no, short **bufs, unsigned int type, int *channels)
{
    int ret = 5;
    unsigned int i = 0;
    int len = 0;
    unsigned int channelNo = 0;
    int link = 0;
    int mode = 0;
    const char *modeName = 0;
    const char *str = 0;
    int f32 = 0;
    char *id = 0;
    struct SAIPDevData *dev = 0;
    struct SAIPSrcData *src = 0;
    struct SAIPDevCBData *cb = 0;
    int devType = 1;
    unsigned int cnt;
    char *s;

    if (saip == 0)
        ret = 5;
    else if (bufs == 0)
        ret = 4;
    else if (channels == 0)
        ret = 4;
    else {
        do {
            ret = SAIPConfData_GetOptDevParam(saip->confData, i, &str, &len);
            if (ret != 1)
                SAIP_SendError(saip, s_081592d8);
            else {
                switch (i) {
                case 0:
                    if (StarRec_PAL_strncmp(str, s_08159318, len) == 0)
                        devType = 1;
                    else if (StarRec_PAL_strncmp(str, s_08158b38, len) == 0)
                        devType = 0;
                    else
                        ret = 6;
                    break;
                case 1:
                    s = internStarRec_PAL_malloc(len + 1);
                    if (s == 0)
                        ret = 2;
                    else if (StarRec_PAL_memcpy(s, str, len) == 0)
                        ret = 3;
                    else
                        s[len] = 0;
                    id = s;
                    break;
                case 2:
                    if (strtoi(str, len, (int *)&channelNo) != 1)
                        ret = 3;
                    else if (channelNo == 0)
                        ret = 6;
                    break;
                case 4:
                    if (strtoi(str, len, &link) != 1)
                        ret = 3;
                    break;
                case 3:
                    if (strtoi(str, len, &f32) != 1)
                        ret = 3;
                    else if (f32 == 0)
                        ret = 6;
                    break;
                case 5:
                    if ((ret = strtoi(str, len, &mode)) != 1)
                        ret = 3;
                    else {
                        ret = SAIPConfData_GetModeName(saip->confData, mode, &modeName);
                        if (ret != 1)
                            SAIP_SendError(saip, s_0815931c);
                    }
                    break;
                }
            }
            i++;
        } while (i <= 5 && ret == 1);
        if (ret == 1) {
            cnt = 0;
            ret = SAIPDevData_DevDataListFind(saip->devDataList, devType, id, &dev);
            if (ret == 1) {
                if (dev == 0 || SAIPDevData_DevDataListGetBuffer(dev, &cb) != 1 ||
                    SAIPDevCBData_GetChannelCnt(cb, &cnt) != 1)
                    ret = 3;
                else if (channelNo > cnt)
                    ret = 6;
                else {
                    ret = SAIP_CreateSrcChannel(cb, saip->f140, channelNo, link, f32, (int (*)(void))modeName, saip,
                                                channels, no + 1, type, &src);
                    if (ret == 1) {
                        ret = SAIPDevCBData_AddSrc(cb, src);
                        if (ret == 1) {
                            unsigned int k = 0;

                            switch (type) {
                            case 0:
                                k = no;
                                ((short **)saip->f164[1])[k] = bufs[no];
                                break;
                            case 1:
                                k = no + saip->dataCnt;
                                ((short **)saip->f164[1])[k] = bufs[no];
                                break;
                            case 2:
                                k = no + saip->dataCnt + saip->refCnt;
                                ((short **)saip->f164[1])[k] = bufs[no];
                                break;
                            default:
                                ret = 4;
                                break;
                            }
                            if (ret == 1) {
                                if (SAIPSrc_SetF20(src, k + 1) != 1)
                                    ret = 3;
                            }
                        }
                    }
                }
            }
        }
    }
    if (id != 0)
        internStarRec_PAL_free(id);
    return ret;
}
