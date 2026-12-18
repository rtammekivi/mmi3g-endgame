/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct a2dp_codecInfo {
    unsigned char type;
    unsigned char *cfg;
};

struct a2dp_peer {
    char pad0[60];
    unsigned lap;
    unsigned short nap;
};

extern struct a2dp_encoder *a2dp_srcs __asm__("d_083b7075+15");
extern struct a2dp_decoder *a2dp_sinks __asm__("d_083b7075+7");
extern int a2dp_nsrcs __asm__("d_083b7075+11");
extern int a2dp_nsinks __asm__("d_083b7075+3");

struct a2dp_codecInfo *btp_info(struct a2dp_conn *c) __asm__("FUN_082143c8");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void sbc_clear(void *p) __asm__("FUN_08215ba8");
void sbc_synthClear(void *p) __asm__("FUN_08218420");
void a2dp_sbcSetup(void *sbc, struct a2dp_codecInfo *info) __asm__("FUN_08204e3c");
int a2dp_codecParams(struct a2dp_codecInfo *info, int *channels, int *rate) __asm__("FUN_08204fd8");
int a2dp_adaptBitrate(struct a2dp_conn *c) __asm__("FUN_082055b8");
int StarRec_PAL_Audio_CreateAudioOptionsParam(int a, int b, unsigned short channels, int d, void **opts)
    __asm__("FUN_0804713c");
int StarRec_PAL_AudioOut_Open(void **h, void *opts, unsigned short rate, int size, int count) __asm__("FUN_08047874");
const char *StarRec_PAL_AudioOut_GetErrorText(int err) __asm__("FUN_08046e48");
int StarRec_PAL_AudioIn_Open(void **h, void *opts, unsigned short rate, int size, int count,
                             int (*cb)(struct a2dp_conn *c, const void *src, unsigned int n, int flags),
                             struct a2dp_conn *c) __asm__("FUN_080469b0");
int StarRec_PAL_AudioIn_Start(void *h) __asm__("FUN_08047b4c");
int StarRec_PAL_AudioIn_Stop(void *h) __asm__("FUN_08047f3c");
int StarRec_PAL_AudioIn_Close(void **h) __asm__("FUN_08046aac");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
const char *a2dp_channelModeStr(unsigned char mode) __asm__("FUN_08204f88");
void a2dp_connData(struct a2dp_conn *c, void *arg) __asm__("FUN_08203680");
int StarRec_PAL_ThreadInit(void **t, const char *name, int prio) __asm__("FUN_08048770");
int StarRec_PAL_ThreadCreate(void *thread, void (*func)(struct a2dp_conn *), void *arg) __asm__("FUN_08048984");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **t) __asm__("FUN_08046a58");
void a2dp_sbcEncThread(struct a2dp_conn *c) __asm__("FUN_08208330");
void a2dp_playThread(struct a2dp_conn *c) __asm__("FUN_08207ba4");
void a2dp_encThread(struct a2dp_conn *c) __asm__("FUN_08207dfc");
void a2dp_decThread(struct a2dp_conn *c) __asm__("FUN_08207efc");
void a2dp_sbcDecThread(struct a2dp_conn *c) __asm__("FUN_082084f8");
void a2dp_sendThread(struct a2dp_conn *c) __asm__("FUN_0820885c");
int MediaRm_RingEncodeFormat(int a, int b, unsigned short channels, int d, void **opts) __asm__("FUN_0822f5a8");
int MediaRm_RingOpen(void **h, void *opts, unsigned short rate, int size, int count) __asm__("FUN_0822f748");
const char *MediaRm_ErrorString(int err) __asm__("FUN_0822fc40");
int MediaRm_PcmOpen(void **h, void *opts, unsigned short rate, int size, int count,
                    int (*cb)(struct a2dp_conn *c, const void *src, unsigned int n, int flags),
                    struct a2dp_conn *c) __asm__("FUN_0822fcf0");
int MediaRm_PcmStart(void *p) __asm__("FUN_0822fe54");
int MediaRm_PcmStop(void *p) __asm__("FUN_0822fe9c");
int MediaRm_PcmClose(void **pp) __asm__("FUN_0822ffc8");
int a2dp_pcmWriteSamples(struct a2dp_conn *c, const void *src, unsigned int n, int flags) __asm__("FUN_08208bf0");
int a2dp_pcmWriteBytes(struct a2dp_conn *c, const void *src, unsigned int n, int flags) __asm__("FUN_08208c6c");
unsigned short sbc_frameLen(void *s) __asm__("FUN_0821546c");
int bt_addrFormat(unsigned lap, unsigned short nap, char *buf) __asm__("FUN_0820230c");
unsigned int avdtp_respond(struct a2dp_conn *c, int accept) __asm__("FUN_082142c8");
void MediaRm_ReplyPending(void *dev) __asm__("FUN_081fed0c");
int MediaRm_ResMgr_StatusChange(void *rm, int status) __asm__("FUN_081ffd38");

struct MediaRm_ringHead {
    char pad0[0x34];
    void (*notify)(void *arg);
    void *notifyArg;
};

static void a2dp_notifyStream(void *ring)
{
    struct MediaRm_ringHead *r = ring;
    char *dev;

    if (r == 0 || r->notify != MediaRm_ReplyPending || (dev = r->notifyArg) == 0)
        return;
    MediaRm_ResMgr_StatusChange(*(void **)(dev + 0x12c), 4);
}

static inline int a2dp_reserve(struct a2dp_conn *c, const char *name)
{
    int ret = 15;
    int i;
    struct a2dp_encoder *e;
    struct a2dp_decoder *d;

    if (c->encoder != 0 || c->decoder != 0)
        ret = 9;
    else if (c->isSink == 1) {
        for (i = 0, e = a2dp_srcs; e != 0 && i < a2dp_nsrcs; i++, e++) {
            if (e->name != 0 && StarRec_PAL_strcmp(e->name, name) == 0) {
                if (e->f3c == 1)
                    ret = 9;
                else {
                    e->f3c = 1;
                    ret = 0;
                    c->encoder = e;
                }
                break;
            }
        }
    } else if (c->isSink == 0) {
        for (i = 0, d = a2dp_sinks; d != 0 && i < a2dp_nsinks; i++, d++) {
            if (d->name != 0 && StarRec_PAL_strcmp(d->name, name) == 0) {
                if (d->f3c == 1)
                    ret = 9;
                else {
                    d->f3c = 1;
                    ret = 0;
                    c->decoder = d;
                }
                break;
            }
        }
        if (c->decoder == 0)
            ret = 14;
    } else
        ret = 16;
    return ret;
}

static inline unsigned char a2dp_audioOutOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    void *opts = 0;
    int channels;
    int rate;
    int r;
    char addr[32];
    char buf[1000];

    if (c == 0)
        return 11;
    if (c->encoder->rates[0] != 0)
        c->encoder->resample = 1;
    c->encoder->seqValid = 0;
    sbc_clear(&c->encoder->sbc);
    a2dp_sbcSetup(&c->encoder->sbc, info);
    if (a2dp_codecParams(info, &channels, &rate) == 0)
        return 1;
    c->encoder->channels = channels;
    c->encoder->maxRate = rate;
    c->encoder->n0 = c->encoder->f18;
    c->encoder->n2 = c->encoder->f20;
    c->encoder->n4 = c->encoder->f20;
    a2dp_adaptBitrate(c);
    if (StarRec_PAL_Audio_CreateAudioOptionsParam(c->encoder->f08, c->encoder->f04, c->encoder->channels,
                                                  c->encoder->f0c, &opts) != 0) {
        a2dp_connData(c, "Unable to set audio options");
        return 1;
    }
    r = StarRec_PAL_AudioOut_Open(&c->encoder->audioOut, opts, c->encoder->rate, c->encoder->f20, c->encoder->f1c);
    if (r != 0) {
        StarRec_PAL_sprintf(buf, "Audio output device could not be opened (%s)",
                            StarRec_PAL_AudioOut_GetErrorText(r));
        c->encoder->f40 = 0;
        a2dp_connData(c, buf);
        return 1;
    }
    if (c->encoder->resample == 1)
        StarRec_PAL_sprintf(buf, "Audio output device opened successfully (A2DP: %i Hz, Audio device: %i Hz, %s)",
                            c->encoder->maxRate, c->encoder->rate, a2dp_channelModeStr(info->cfg[0]));
    else
        StarRec_PAL_sprintf(buf, "Audio output device opened successfully (%i Hz, %s)", c->encoder->maxRate,
                            a2dp_channelModeStr(info->cfg[0]));
    a2dp_connData(c, buf);
    c->encoder->f40 = 1;
    if (c->encoder->running != 0)
        return 9;
    c->encoder->running = 1;
    if (c->media.pad0[12] == 3) {
        if (info->type != 0)
            return 11;
        if (StarRec_PAL_ThreadInit(&c->encoder->thread0, "Thread for SBC decoding", c->encoder->f10 + 3) != 0)
            return 1;
        if (StarRec_PAL_ThreadInit(&c->encoder->thread1, "Thread for PCM playing", c->encoder->f10 + 3) != 0) {
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        if (StarRec_PAL_ThreadCreate(c->encoder->thread0, a2dp_sbcEncThread, c) != 0) {
            StarRec_PAL_ThreadDeInit(&c->encoder->thread1);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        if (StarRec_PAL_ThreadCreate(c->encoder->thread1, a2dp_playThread, c) != 0) {
            StarRec_PAL_ThreadWait(c->encoder->thread0, 0);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread1);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        return 0;
    }
    bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap, ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
    return 1;
}

static inline unsigned char a2dp_ringOutOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    void *opts = 0;
    int channels;
    int rate;
    int r;
    char addr[32];
    char buf[1000];

    if (c == 0)
        return 11;
    if (c->encoder->rates[0] != 0)
        c->encoder->resample = 1;
    c->encoder->seqValid = 0;
    sbc_clear(&c->encoder->sbc);
    a2dp_sbcSetup(&c->encoder->sbc, info);
    if (a2dp_codecParams(info, &channels, &rate) == 0)
        return 1;
    c->encoder->channels = channels;
    c->encoder->maxRate = rate;
    c->encoder->n0 = c->encoder->f18;
    c->encoder->n2 = c->encoder->f20;
    c->encoder->n4 = c->encoder->f20;
    a2dp_adaptBitrate(c);
    if (MediaRm_RingEncodeFormat(c->encoder->f08, c->encoder->f04, c->encoder->channels, c->encoder->f0c,
                                 &opts) != 0) {
        a2dp_connData(c, "Unable to set media options");
        return 1;
    }
    r = MediaRm_RingOpen(&c->encoder->ring, opts, c->encoder->rate, c->encoder->f20, c->encoder->f1c);
    if (r != 0) {
        StarRec_PAL_sprintf(buf, "Media output device could not be opened (%s)", MediaRm_ErrorString(r));
        c->encoder->f40 = 0;
        a2dp_connData(c, buf);
        return 1;
    }
    a2dp_notifyStream(c->encoder->ring);
    if (c->encoder->resample == 1)
        StarRec_PAL_sprintf(buf, "Media output device opened successfully (A2DP: %i Hz, Audio device: %i Hz, %s)",
                            c->encoder->maxRate, c->encoder->rate, a2dp_channelModeStr(info->cfg[0]));
    else
        StarRec_PAL_sprintf(buf, "Media output device opened successfully (%i Hz, %s)", c->encoder->maxRate,
                            a2dp_channelModeStr(info->cfg[0]));
    a2dp_connData(c, buf);
    c->encoder->f40 = 1;
    if (c->encoder->running != 0)
        return 9;
    c->encoder->running = 1;
    if (c->media.pad0[12] == 3) {
        if (info->type != 0)
            return 11;
        if (StarRec_PAL_ThreadInit(&c->encoder->thread0, "Thread for SBC decoding", c->encoder->f10 + 3) != 0)
            return 1;
        if (StarRec_PAL_ThreadInit(&c->encoder->thread1, "Thread for PCM playing", c->encoder->f10 + 3) != 0) {
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        if (StarRec_PAL_ThreadCreate(c->encoder->thread0, a2dp_sbcEncThread, c) != 0) {
            StarRec_PAL_ThreadDeInit(&c->encoder->thread1);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        if (StarRec_PAL_ThreadCreate(c->encoder->thread1, a2dp_playThread, c) != 0) {
            StarRec_PAL_ThreadWait(c->encoder->thread0, 0);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread1);
            StarRec_PAL_ThreadDeInit(&c->encoder->thread0);
            return 1;
        }
        return 0;
    }
    bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap, ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
    return 1;
}

static inline unsigned char a2dp_streamOutOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    int ret = 0;
    void *opts = 0;
    int channels;
    int rate;
    int r;
    char addr[32];
    char buf[1000];

    if (c == 0)
        ret = 11;
    else {
        if (c->f184 == 1)
            c->encoder->resample = 1;
        c->encoder->seqValid = 0;
        if (a2dp_codecParams(info, &channels, &rate) == 0)
            ret = 1;
        else {
            c->encoder->channels = channels;
            c->encoder->maxRate = rate;
            c->encoder->n0 = c->encoder->f18;
            c->encoder->n2 = c->encoder->f20;
            c->encoder->n4 = c->encoder->f20;
            a2dp_adaptBitrate(c);
            if (MediaRm_RingEncodeFormat(c->encoder->f08, c->encoder->f04, c->encoder->channels, c->encoder->f0c,
                                         &opts) != 0) {
                a2dp_connData(c, "Unable to set audio options");
                ret = 1;
            }
            r = MediaRm_RingOpen(&c->encoder->ring, opts, c->encoder->maxRate, c->encoder->f20, c->encoder->f1c);
            if (r != 0) {
                StarRec_PAL_sprintf(buf, "Media output device could not be opened (%s)", MediaRm_ErrorString(r));
                c->encoder->f40 = 0;
                a2dp_connData(c, buf);
                ret = 1;
            } else {
                a2dp_notifyStream(c->encoder->ring);
                StarRec_PAL_sprintf(buf, "Audio output device opened successfully");
                a2dp_connData(c, buf);
                c->encoder->f40 = 1;
                if (c->encoder->running != 0)
                    ret = 9;
                else {
                    c->encoder->running = 1;
                    if (c->media.pad0[12] == 3) {
                        StarRec_PAL_ThreadInit(&c->encoder->thread2, "Thread for media out", c->encoder->f10 + 3);
                        if (StarRec_PAL_ThreadCreate(c->encoder->thread2, a2dp_encThread, c) != 0)
                            ret = 1;
                        else
                            ret = 0;
                    } else {
                        bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap,
                                      ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

static inline int a2dp_audioInOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    int ret = 0;
    void *opts = 0;
    int channels;
    int rate;
    int n;
    unsigned short len;
    unsigned int kbps;
    char addr[32];
    char buf[256];

    if (c == 0)
        ret = 11;
    else {
        if (c->decoder->rates[0] != 0)
            c->decoder->resample = 1;
        c->decoder->f854 = 0;
        sbc_synthClear(&c->decoder->sbc);
        a2dp_sbcSetup(&c->decoder->sbc, info);
        if (a2dp_codecParams(info, &channels, &rate) == 0)
            ret = 1;
        else {
            c->decoder->channels = channels;
            c->decoder->maxRate = rate;
            c->decoder->n0 = c->decoder->f18;
            c->decoder->n2 = c->decoder->f20;
            c->decoder->n4 = c->decoder->f20;
            a2dp_adaptBitrate(c);
            if (StarRec_PAL_Audio_CreateAudioOptionsParam(c->decoder->f08, c->decoder->f04, c->decoder->channels,
                                                          c->decoder->f0c, &opts) != 0) {
                a2dp_connData(c, "Unable to set audio options");
                ret = 1;
            } else {
                n = c->decoder->f14 / c->decoder->channels / 2;
                if (StarRec_PAL_AudioIn_Open(&c->decoder->audioIn, opts, c->decoder->rate, n * c->decoder->f18, n,
                                             a2dp_pcmWriteSamples, c) != 0) {
                    c->decoder->f40 = 0;
                    a2dp_connData(c, "StarRec_PAL_AudioIn_Open() failed");
                    ret = 1;
                } else {
                    len = sbc_frameLen(&c->decoder->sbc);
                    c->decoder->f850 = c->decoder->sbc.bitpool;
                    kbps = len * c->decoder->maxRate * 8 / c->decoder->sbc.subbands / c->decoder->sbc.blocks;
                    StarRec_PAL_sprintf(buf, "Used SBC bitpool value: %i (--> %i kBit / sec.)", c->decoder->f850,
                                        kbps >> 10);
                    a2dp_connData(c, buf);
                    if (c->decoder->maxRate != c->decoder->rate)
                        StarRec_PAL_sprintf(buf,
                                            "Audio input device opened successfully (A2DP: %i Hz, Audio device: %i Hz, %s)",
                                            c->decoder->maxRate, c->decoder->rate, a2dp_channelModeStr(info->cfg[0]));
                    else
                        StarRec_PAL_sprintf(buf, "Audio input device opened successfully (%i Hz, %s)",
                                            c->decoder->maxRate, a2dp_channelModeStr(info->cfg[0]));
                    a2dp_connData(c, buf);
                    c->decoder->f40 = 1;
                    if (c->decoder->running == 0) {
                        c->decoder->running = 1;
                        if (c->media.pad0[12] == 3) {
                            if (info->type != 0)
                                ret = 11;
                            else {
                                if (c->decoder->maxRate != c->decoder->rate) {
                                    if (StarRec_PAL_ThreadInit(&c->decoder->thread1, "Thread for PCM converting",
                                                               c->decoder->f10 + 3) != 0)
                                        ret = 1;
                                    else if (StarRec_PAL_ThreadCreate(c->decoder->thread1, a2dp_decThread, c) != 0)
                                        ret = 1;
                                }
                                if (ret != 1) {
                                    if (StarRec_PAL_ThreadInit(&c->decoder->thread0, "Thread for SBC encoding",
                                                               c->decoder->f10 + 3) != 0)
                                        ret = 1;
                                    else if (StarRec_PAL_ThreadCreate(c->decoder->thread0, a2dp_sbcDecThread, c) != 0)
                                        ret = 1;
                                    else if (StarRec_PAL_AudioIn_Start(c->decoder->audioIn) != 0)
                                        ret = 1;
                                    else if (ret != 0) {
                                        c->decoder->running = 0;
                                        StarRec_PAL_AudioIn_Stop(c->decoder->audioIn);
                                        StarRec_PAL_AudioIn_Close(&c->decoder->audioIn);
                                        if (c->decoder->thread1 != 0) {
                                            StarRec_PAL_ThreadWait(c->decoder->thread1, 0);
                                            StarRec_PAL_ThreadDeInit(&c->decoder->thread1);
                                        }
                                        if (c->decoder->thread0 != 0) {
                                            StarRec_PAL_ThreadWait(c->decoder->thread0, 0);
                                            StarRec_PAL_ThreadDeInit(&c->decoder->thread0);
                                        }
                                    }
                                }
                            }
                        } else {
                            bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap,
                                          ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
                            ret = 1;
                        }
                    } else
                        ret = 9;
                }
            }
        }
    }
    return ret;
}

static inline int a2dp_pcmInOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    int ret = 0;
    void *opts = 0;
    int channels;
    int rate;
    int n;
    unsigned short len;
    unsigned int kbps;
    char addr[32];
    char buf[256];

    if (c == 0)
        ret = 11;
    else {
        if (c->decoder->rates[0] != 0)
            c->decoder->resample = 1;
        c->decoder->f854 = 0;
        sbc_synthClear(&c->decoder->sbc);
        a2dp_sbcSetup(&c->decoder->sbc, info);
        if (a2dp_codecParams(info, &channels, &rate) == 0)
            ret = 1;
        else {
            c->decoder->channels = channels;
            c->decoder->maxRate = rate;
            c->decoder->n0 = c->decoder->f18;
            c->decoder->n2 = c->decoder->f20;
            c->decoder->n4 = c->decoder->f20;
            a2dp_adaptBitrate(c);
            if (MediaRm_RingEncodeFormat(c->decoder->f08, c->decoder->f04, c->decoder->channels, c->decoder->f0c,
                                         &opts) != 0) {
                a2dp_connData(c, "Unable to set audio options");
                ret = 1;
            } else {
                n = c->decoder->f14 / c->decoder->channels;
                if (MediaRm_PcmOpen(&c->decoder->pcm, opts, c->decoder->rate, n * c->decoder->f18, n,
                                    a2dp_pcmWriteBytes, c) != 0) {
                    c->decoder->f40 = 0;
                    a2dp_connData(c, "MediaStreamIn_Open() failed");
                    ret = 1;
                } else {
                    len = sbc_frameLen(&c->decoder->sbc);
                    c->decoder->f850 = c->decoder->sbc.bitpool;
                    kbps = len * c->decoder->maxRate * 8 / c->decoder->sbc.subbands / c->decoder->sbc.blocks;
                    StarRec_PAL_sprintf(buf, "Used SBC bitpool value: %i (--> %i kBit / sec.)", c->decoder->f850,
                                        kbps >> 10);
                    a2dp_connData(c, buf);
                    if (c->decoder->maxRate != c->decoder->rate)
                        StarRec_PAL_sprintf(buf,
                                            "MediaStream input device opened successfully (A2DP: %i Hz, media stream device: %i Hz, %s)",
                                            c->decoder->maxRate, c->decoder->rate, a2dp_channelModeStr(info->cfg[0]));
                    else
                        StarRec_PAL_sprintf(buf, "MediaStream input device opened successfully (%i Hz, %s)",
                                            c->decoder->maxRate, a2dp_channelModeStr(info->cfg[0]));
                    a2dp_connData(c, buf);
                    c->decoder->f40 = 1;
                    if (c->decoder->running == 0) {
                        c->decoder->running = 1;
                        if (c->media.pad0[12] == 3) {
                            if (info->type != 0)
                                ret = 11;
                            else {
                                if (c->decoder->maxRate != c->decoder->rate) {
                                    if (StarRec_PAL_ThreadInit(&c->decoder->thread1, "Thread for PCM converting",
                                                               c->decoder->f10 + 3) != 0)
                                        ret = 1;
                                    else if (StarRec_PAL_ThreadCreate(c->decoder->thread1, a2dp_decThread, c) != 0)
                                        ret = 1;
                                }
                                if (ret != 1) {
                                    if (StarRec_PAL_ThreadInit(&c->decoder->thread0, "Thread for SBC encoding",
                                                               c->decoder->f10 + 3) != 0)
                                        ret = 1;
                                    else if (StarRec_PAL_ThreadCreate(c->decoder->thread0, a2dp_sbcDecThread, c) != 0)
                                        ret = 1;
                                    else if (MediaRm_PcmStart(c->decoder->pcm) != 0)
                                        ret = 1;
                                    else if (ret != 0) {
                                        c->decoder->running = 0;
                                        MediaRm_PcmStop(c->decoder->pcm);
                                        MediaRm_PcmClose(&c->decoder->pcm);
                                        if (c->decoder->thread1 != 0) {
                                            StarRec_PAL_ThreadWait(c->decoder->thread1, 0);
                                            StarRec_PAL_ThreadDeInit(&c->decoder->thread1);
                                        }
                                        if (c->decoder->thread0 != 0) {
                                            StarRec_PAL_ThreadWait(c->decoder->thread0, 0);
                                            StarRec_PAL_ThreadDeInit(&c->decoder->thread0);
                                        }
                                    }
                                }
                            }
                        } else {
                            bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap,
                                          ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
                            ret = 1;
                        }
                    } else
                        ret = 9;
                }
            }
        }
    }
    return ret;
}

static inline int a2dp_streamInOpen(struct a2dp_conn *c, struct a2dp_codecInfo *info)
{
    int ret = 0;
    void *opts = 0;
    int channels;
    int rate;
    int n;
    char addr[32];
    char buf[1000];

    if (c == 0)
        ret = 11;
    else {
        if (c->f184 == 1)
            c->decoder->resample = 1;
        c->decoder->f854 = 0;
        if (a2dp_codecParams(info, &channels, &rate) == 0)
            ret = 1;
        else {
            c->decoder->channels = channels;
            c->decoder->maxRate = rate;
            c->decoder->n0 = c->decoder->f18;
            c->decoder->n2 = c->decoder->f20;
            c->decoder->n4 = c->decoder->f20;
            a2dp_adaptBitrate(c);
            if (MediaRm_RingEncodeFormat(c->decoder->f08, c->decoder->f04, c->decoder->channels, c->decoder->f0c,
                                         &opts) != 0) {
                a2dp_connData(c, "Unable to set audio options");
                ret = 1;
            } else {
                n = c->decoder->f14 / c->decoder->channels;
                if (MediaRm_PcmOpen(&c->decoder->pcm, opts, c->decoder->rate, n * c->decoder->f18, n,
                                    a2dp_pcmWriteBytes, c) != 0) {
                    c->decoder->f40 = 0;
                    a2dp_connData(c, "MediaStreamIn_Open() failed");
                    ret = 1;
                } else {
                    StarRec_PAL_sprintf(buf, "Media input device opened successfully");
                    a2dp_connData(c, buf);
                    c->decoder->f40 = 1;
                    if (c->decoder->running == 0) {
                        c->decoder->running = 1;
                        if (c->media.pad0[12] == 3) {
                            StarRec_PAL_ThreadInit(&c->decoder->thread2, "Thread for Audio in", c->decoder->f10 + 3);
                            if (StarRec_PAL_ThreadCreate(c->decoder->thread2, a2dp_sendThread, c) != 0)
                                ret = 1;
                            else
                                ret = 0;
                        } else {
                            bt_addrFormat(((struct a2dp_peer *)c->mediaAddr)->lap,
                                          ((struct a2dp_peer *)c->mediaAddr)->nap, addr);
                            ret = 1;
                        }
                    } else
                        ret = 9;
                }
            }
        }
    }
    return ret;
}

static inline unsigned char a2dp_openDev(struct a2dp_codecInfo *info, struct a2dp_conn *c)
{
    unsigned char ret;
    int err = 0;
    int r;

    r = a2dp_reserve(c, c->name);
    ret = r;
    err = r;
    if (err == 0) {
        info = btp_info(c);
        if (info == 0)
            ret = 1;
        else {
            if (c->isSink == 1) {
                int emode = c->encoder->outMode;

                if (emode == 0) {
                    if (c->f184 == 1) {
                        ret = a2dp_audioOutOpen(c, info);
                    } else {
                        ret = 1;
                    }
                } else if (emode == 1) {
                    if (c->f184 == 1) {
                        ret = a2dp_ringOutOpen(c, info);
                    } else {
                        ret = a2dp_streamOutOpen(c, info);
                    }
                }
            } else if (c->isSink == 0) {
                int dmode = c->decoder->outMode;

                if (dmode == 0) {
                    if (c->f184 == 1) {
                        ret = a2dp_audioInOpen(c, info);
                    } else {
                        ret = 1;
                    }
                } else if (dmode == 1) {
                    if (c->f184 == 1) {
                        ret = a2dp_pcmInOpen(c, info);
                    } else {
                        ret = a2dp_streamInOpen(c, info);
                    }
                }
            } else
                ret = 1;
        }
    }
    return ret;
}

void a2dp_audioOpen(struct a2dp_conn *c, void *arg) __asm__("FUN_08205b5c");

void a2dp_audioOpen(struct a2dp_conn *c, void *arg)
{
    unsigned char ret;

    if (c == 0)
        return;
    if (arg != 0) {
        ret = a2dp_openDev(btp_info(c), c);
        c->ev.b1 = ret;
        if (c->nstart > 0) {
            if (ret != 0) {
                c->ev.b2 = '1';
                a2dp_connData(c, "Audio device could not be opened; the stream will be closed");
                avdtp_respond(c, 1);
            } else
                c->ev.b2 = -1;
            c->nstart--;
            c->nsent--;
            c->ev.type = 3;
        } else if (c->nstartRsp > 0) {
            if (ret != 0) {
                c->ev.b2 = '1';
                a2dp_connData(c, "Audio device could not be opened; the stream will be closed");
                avdtp_respond(c, 1);
            } else
                c->ev.b2 = -1;
            c->nstartRsp--;
            c->nsent--;
            c->ev.type = 6;
        }
        a2dp_connEmit(c);
    }
}
