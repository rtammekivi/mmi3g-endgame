#include "pal.h"
#include "asound.h"

#define NULL ((void *)0)

#define AUDIO_OK 0
#define AUDIO_ERR_PARAM 1
#define AUDIO_ERR_INTERNAL 2
#define AUDIO_ERR_DEVICE_ID 3
#define AUDIO_ERR_SAMPLE_RATE 4
#define AUDIO_ERR_BUFFER_SIZE 5
#define AUDIO_ERR_PACKAGE_SIZE 6
#define AUDIO_ERR_OPEN 7
#define AUDIO_ERR_CLEAR 8
#define AUDIO_ERR_START 9
#define AUDIO_ERR_READ 10
#define AUDIO_ERR_STOP 11
#define AUDIO_ERR_CLOSE 12
#define AUDIO_ERR_VERSION 13

#define AUDIOOUT_ERR_OPEN 6
#define AUDIOOUT_ERR_WRITE 7
#define AUDIOOUT_ERR_PACKAGE_SIZE 8
#define AUDIOOUT_ERR_STOP 9
#define AUDIOOUT_ERR_CLEAR 10
#define AUDIOOUT_ERR_CLOSE 11
#define AUDIOOUT_ERR_QUEUE_FULL 12

#define AUDIOIN_EVENT_DATA 0
#define AUDIOIN_EVENT_ERROR 2
#define AUDIOIN_EVENT_READ_ERROR 10

#define AUDIOIN_CLOSED 0
#define AUDIOIN_STOPPED 1
#define AUDIOIN_RUNNING 2

#define AUDIOOUT_CLOSED 0
#define AUDIOOUT_IDLE 1
#define AUDIOOUT_PLAYING 2
#define AUDIOOUT_ABORTING 3
#define AUDIOOUT_DRAINING 4
#define AUDIOOUT_FLUSHING 5

typedef void (*StarRec_PAL_AudioInCallback)(void *ctx, void *data, unsigned int frames, int event);
typedef void (*StarRec_PAL_AudioOutCallback)(void *ctx, void *data);

typedef struct {
    unsigned int format;
    unsigned int card;
    unsigned int device;
    unsigned int voices;
    unsigned int interleave;
} AudioOptions;

typedef struct {
    unsigned int card;
    unsigned int device;
} AudioDevice;

typedef struct {
    unsigned int format;
    unsigned int voices;
    int rate;
    unsigned int maxPackets;
    unsigned int frames;
    unsigned int version;
    const char *name;
    unsigned int nonInterleaved;
    StarRec_PAL_AudioInCallback callback;
    void *ctx;
} StarRec_PAL_AudioDeviceParam;

typedef struct {
    snd_pcm_t *handle;
    snd_pcm_channel_info_t info;
    unsigned int bufferSize;
    AudioOptions options;
    int unused;
    AudioDevice device;
    int state;
    int errorLine;
    StarRec_PAL_Sema dataSema;
    StarRec_PAL_Sema stopSema;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread thread;
    StarRec_PAL_AudioInCallback callback;
    void *ctx;
    unsigned int frames;
    short buffer[];
} AudioIn;

typedef struct {
    void *data;
    int frames;
    StarRec_PAL_AudioOutCallback done;
    void *ctx;
} AudioPacket;

typedef struct {
    snd_pcm_t *handle;
    snd_pcm_channel_info_t info;
    unsigned int bufferSize;
    AudioOptions options;
    int state;
    int endOfStream;
    int error;
    StarRec_PAL_Sema dataSema;
    StarRec_PAL_Sema stopSema;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread thread;
    unsigned int queueSize;
    unsigned int frames;
    unsigned int pending;
    unsigned int fragSize;
    unsigned int tail;
    unsigned int head;
    unsigned int current;
    AudioDevice device;
    AudioPacket queue[];
} AudioOut;

static short silence[256];
int audioDebugLevel;

int StarRec_PAL_Audio_InitImplementation(void)
{
    return 0;
}

int StarRec_PAL_Audio_DeInitImplementation(void)
{
    return 0;
}

int StarRec_PAL_Audio_CreateAudioOptionsParam(unsigned int format, unsigned int device, const unsigned int voices,
                                              const char *mode, unsigned int *options)
{
    int ret = 0;

    if (format > 1)
        ret = -1;
    else if (device > 15)
        ret = -1;
    else if (voices < 1 || voices > 16)
        ret = -1;
    else if (mode == NULL)
        ret = -1;
    else if (*mode == '\0')
        ret = -1;
    else if (options == NULL)
        ret = -1;
    else if (*options != 0)
        ret = -1;
    else {
        if (StarRec_PAL_strncmp(mode, "Sample", 6) == 0)
            ;
        else if (StarRec_PAL_strncmp(mode, "Frame", 5) == 0)
            *options ^= 1;
        else
            ret = -1;
        if (ret == 0)
            *options = (((*options << 4 ^ (voices - 1)) << 4 ^ device) << 4) ^ format;
    }
    return ret;
}

static int AudioIn_Thread(void *arg)
{
    AudioIn *in;
    int ret = AUDIO_OK;
    unsigned int size;
    snd_pcm_channel_status_t *status;
    snd_pcm_channel_status_t st;
    short *buffer;
    int n;
    int handled;
    int offset = 0;

    if (arg != NULL) {
        in = arg;
        size = in->frames * in->options.voices * sizeof(short);
        status = internStarRec_PAL_calloc(1, sizeof(snd_pcm_channel_status_t));
        if (status == NULL) {
            in->errorLine = 474;
        } else {
            buffer = in->buffer;
            while (in->state != AUDIOIN_CLOSED) {
                if ((n = StarRec_PAL_SemaWait(in->dataSema)) != 0) {
                    in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_ERROR);
                    in->errorLine = 489;
                }
                if (in->state == AUDIOIN_CLOSED)
                    continue;
                if ((n = snd_pcm_capture_go(in->handle)) < 0) {
                    in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_ERROR);
                    in->errorLine = 518;
                }
                while (in->errorLine == 0 && in->state == AUDIOIN_RUNNING) {
                    handled = 0;
                    n = snd_pcm_plugin_read(in->handle, buffer, size);
                    if (n <= 0) {
                        StarRec_PAL_memset(&st, 0, sizeof(st));
                        st.channel = SND_PCM_CHANNEL_CAPTURE;
                        if (snd_pcm_plugin_status(in->handle, &st) < 0) {
                            in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_READ_ERROR);
                            in->errorLine = 557;
                        } else {
                            switch (st.status) {
                            case SND_PCM_STATUS_UNDERRUN:
                                handled = 1;
                                n = snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE);
                                break;
                            case SND_PCM_STATUS_OVERRUN:
                                snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE);
                                n = snd_pcm_plugin_read(in->handle, buffer, size);
                                break;
                            case SND_PCM_STATUS_READY:
                                if (snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE) < 0) {
                                    in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_READ_ERROR);
                                    in->errorLine = 599;
                                }
                                handled = 1;
                                break;
                            default:
                                handled = 1;
                                if (snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE) < 0) {
                                    in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_READ_ERROR);
                                    in->errorLine = 620;
                                }
                                break;
                            }
                        }
                    }
                    if (!handled) {
                        if (n != size) {
                            in->callback(in->ctx, NULL, 0, AUDIOIN_EVENT_READ_ERROR);
                        } else if (in->state == AUDIOIN_RUNNING) {
                            in->callback(in->ctx, (short *)((char *)buffer + offset), n / sizeof(short), AUDIOIN_EVENT_DATA);
                        }
                    }
                }
                if ((n = snd_pcm_plugin_flush(in->handle, SND_PCM_CHANNEL_CAPTURE)) < 0)
                    in->errorLine = 683;
                if (snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE) != 0)
                    in->errorLine = 693;
                StarRec_PAL_memset(status, 0, sizeof(snd_pcm_channel_status_t));
                status->channel = SND_PCM_CHANNEL_CAPTURE;
                if (snd_pcm_plugin_status(in->handle, status) != 0)
                    in->errorLine = 708;
                if (status->count != 0)
                    in->errorLine = 714;
                if (StarRec_PAL_SemaSignal(in->stopSema) != 0)
                    in->errorLine = 722;
            }
            internStarRec_PAL_free(status);
        }
    } else {
        ret = AUDIO_ERR_INTERNAL;
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

static int AudioOut_PeekPacket(AudioOut *out, void **data, int *frames, StarRec_PAL_AudioOutCallback *done,
                               void **ctx)
{
    int ok = 1;
    AudioPacket *queue;
    unsigned int index;

    if (out == NULL || data == NULL || frames == NULL || done == NULL || ctx == NULL) {
        ok = 0;
    } else {
        queue = out->queue;
        index = out->current;
        if (index == -1 || index == out->tail) {
            ok = 0;
        } else {
            *data = queue[index].data;
            *frames = queue[index].frames;
            *done = queue[index].done;
            *ctx = queue[index].ctx;
        }
    }
    if (ok == 0)
        return 0;
    return ok;
}

static inline int AudioOut_PopPacket(AudioOut *out, void **data, int *frames, StarRec_PAL_AudioOutCallback *done,
                                     void **ctx)
{
    int ok = 1;
    AudioPacket *packet;
    AudioPacket *queue;

    if (out == NULL) {
        ok = 0;
    } else if (queue = out->queue, out->head == out->tail) {
        ok = 0;
    } else {
        packet = queue + out->head;
        *data = packet->data;
        *frames = packet->frames;
        *done = packet->done;
        *ctx = packet->ctx;
        out->head = (*(volatile unsigned int *)&out->head + 1) % out->queueSize;
    }
    if (!ok)
        return 0;
    return ok;
}

static inline int AudioOut_WriteAll(AudioOut *out, short *data, int frames)
{
    int ok = 1;
    int n;
    int tries = 0;

    if (out == NULL || data == NULL) {
        ok = 0;
    } else {
        n = snd_pcm_plugin_write(out->handle, data, frames * 2);
        if (n < frames * 2) {
            do {
                snd_pcm_channel_status_t st;

                StarRec_PAL_memset(&st, 0, sizeof(st));
                st.channel = SND_PCM_CHANNEL_PLAYBACK;
                if (snd_pcm_plugin_status(out->handle, &st) != 0) {
                    ok = 0;
                } else {
                    if (st.status == SND_PCM_STATUS_READY || st.status == SND_PCM_STATUS_UNDERRUN) {
                        if (snd_pcm_plugin_prepare(out->handle, SND_PCM_CHANNEL_PLAYBACK) != 0)
                            ok = 0;
                    }
                    if (ok) {
                        if (n < 0) {
                            n = snd_pcm_plugin_write(out->handle, data, frames * 2);
                            if (n < 0)
                                ok = 0;
                        } else {
                            n += snd_pcm_plugin_write(out->handle, data + n / 2, frames * 2 - n);
                        }
                        tries++;
                        if (n < frames * 2)
                            ok = 0;
                    }
                }
            } while (n < frames * 2 && tries != 1 && ok);
        }
    }
    if (ok)
        return ok;
    return 0;
}

static int AudioOut_Thread(void *arg)
{
    AudioOut *out = arg;
    int ret = AUDIO_OK;
    int waiting = 0;
    void *data;
    int frames;
    StarRec_PAL_AudioOutCallback done;
    void *ctx;
    int state;

    if (out == NULL) {
        ret = AUDIO_ERR_INTERNAL;
    } else {
        while (out->state != AUDIOOUT_CLOSED) {
            if (StarRec_PAL_SemaWait(out->dataSema) != 0) {
                ret = AUDIO_ERR_INTERNAL;
                continue;
            }
            state = out->state;
            if (state == AUDIOOUT_CLOSED)
                continue;
            if (state == AUDIOOUT_ABORTING || state == AUDIOOUT_FLUSHING) {
                if (StarRec_PAL_MutexWait(out->mutex) != 0) {
                    StarRec_PAL_MutexSignal(out->mutex);
                    ret = AUDIO_ERR_INTERNAL;
                    continue;
                }
                if (out->state == AUDIOOUT_FLUSHING)
                    snd_pcm_plugin_flush(out->handle, SND_PCM_CHANNEL_PLAYBACK);
                while (out->current != out->tail && ret == AUDIO_OK && out->current != -1) {
                    if (AudioOut_PeekPacket(out, &data, &frames, &done, &ctx) == 0 || data == NULL || done == NULL) {
                        ret = AUDIO_ERR_INTERNAL;
                    } else {
                        out->current = (out->current + 1) % out->queueSize;
                        done(ctx, data);
                        if (out->current == out->tail) {
                            if (snd_pcm_plugin_playback_drain(out->handle) != 0)
                                ret = AUDIO_ERR_INTERNAL;
                            if (snd_pcm_plugin_prepare(out->handle, SND_PCM_CHANNEL_PLAYBACK) != 0)
                                ret = AUDIO_ERR_INTERNAL;
                            out->head = 0;
                            out->tail = 0;
                            out->current = -1;
                            out->pending = 0;
                            out->endOfStream = 0;
                        }
                    }
                }
                if (StarRec_PAL_MutexSignal(out->mutex) != 0)
                    ret = AUDIO_ERR_INTERNAL;
                if (out->state == AUDIOOUT_ABORTING) {
                    if (StarRec_PAL_SemaSignal(out->stopSema) != 0)
                        ret = AUDIO_ERR_INTERNAL;
                }
                out->state = AUDIOOUT_IDLE;
            } else if (state == AUDIOOUT_DRAINING) {
                snd_pcm_plugin_write(out->handle, silence, sizeof(silence));
                snd_pcm_plugin_flush(out->handle, SND_PCM_CHANNEL_PLAYBACK);
                if (StarRec_PAL_MutexWait(out->mutex) != 0) {
                    StarRec_PAL_MutexSignal(out->mutex);
                    ret = AUDIO_ERR_INTERNAL;
                    continue;
                }
                while (out->current != out->tail && ret == AUDIO_OK && out->current != -1) {
                    if (AudioOut_PeekPacket(out, &data, &frames, &done, &ctx) == 0 || data == NULL || done == NULL) {
                        ret = AUDIO_ERR_INTERNAL;
                    } else {
                        out->current = (out->current + 1) % out->queueSize;
                        done(ctx, data);
                    }
                }
                if (out->state == AUDIOOUT_DRAINING)
                    out->state = AUDIOOUT_IDLE;
                out->head = 0;
                out->tail = 0;
                out->current = -1;
                out->pending = 0;
                if (StarRec_PAL_MutexSignal(out->mutex) != 0)
                    ret = AUDIO_ERR_INTERNAL;
            } else if (state == AUDIOOUT_PLAYING) {
                do {
                    if (out->head == out->tail && out->endOfStream == 1) {
                        if (out->state == AUDIOOUT_PLAYING) {
                            out->state = AUDIOOUT_DRAINING;
                            if (StarRec_PAL_SemaSignal(out->dataSema) != 0)
                                ret = AUDIO_ERR_INTERNAL;
                        }
                        out->endOfStream = 0;
                    } else if (StarRec_PAL_MutexWait(out->mutex) != 0) {
                        StarRec_PAL_MutexSignal(out->mutex);
                        ret = AUDIO_ERR_INTERNAL;
                    } else if (AudioOut_PopPacket(out, &data, &frames, &done, &ctx) == 0) {
                        StarRec_PAL_MutexSignal(out->mutex);
                        ret = AUDIO_ERR_INTERNAL;
                    } else if (data == NULL || done == NULL) {
                        StarRec_PAL_MutexSignal(out->mutex);
                        ret = AUDIO_ERR_INTERNAL;
                    } else if (StarRec_PAL_MutexSignal(out->mutex) != 0) {
                        ret = AUDIO_ERR_INTERNAL;
                    } else if (AudioOut_WriteAll(out, data, frames) != 1) {
                        ret = AUDIOOUT_ERR_WRITE;
                    } else {
                        out->pending += frames;
                        if (frames != out->frames * out->options.voices) {
                            if (out->state == AUDIOOUT_PLAYING) {
                                out->state = AUDIOOUT_FLUSHING;
                                if (StarRec_PAL_SemaSignal(out->dataSema) != 0)
                                    ret = AUDIO_ERR_INTERNAL;
                            }
                            out->endOfStream = 0;
                        } else {
                            while (out->pending > out->frames * 2 && !waiting && ret == AUDIO_OK) {
                                if (StarRec_PAL_MutexWait(out->mutex) != 0) {
                                    StarRec_PAL_MutexSignal(out->mutex);
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (AudioOut_PeekPacket(out, &data, &frames, &done, &ctx) == 0) {
                                    StarRec_PAL_MutexSignal(out->mutex);
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (data == NULL || done == NULL) {
                                    StarRec_PAL_MutexSignal(out->mutex);
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (StarRec_PAL_MutexSignal(out->mutex) != 0) {
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (out->pending - frames >= out->frames * 2) {
                                    out->pending -= frames;
                                    out->current = (out->current + 1) % out->queueSize;
                                    done(ctx, data);
                                } else {
                                    waiting = 1;
                                }
                            }
                            waiting = 0;
                        }
                    }
                } while (out->endOfStream == 1 && ret == AUDIO_OK);
            }
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

static int ParseAudioOptions(unsigned int options, AudioOptions *parsed)
{
    int ret = 0;

    if (parsed == NULL) {
        ret = -1;
    } else {
        switch (options & 0xF) {
        case 0:
            parsed->format = 0;
            break;
        case 1:
            parsed->format = 1;
            break;
        default:
            ret = -1;
            break;
        }
        if (ret == 0) {
            switch (options & 0xF0) {
            case 0x00:
                parsed->card = 0;
                parsed->device = 0;
                break;
            case 0xC0:
                parsed->card = 0;
                parsed->device = 3;
                break;
            case 0xD0:
                parsed->card = 0;
                parsed->device = 4;
                break;
            case 0x10:
                parsed->card = 0;
                parsed->device = 1;
                break;
            case 0x20:
                parsed->card = 0;
                parsed->device = 2;
                break;
            case 0x30:
                parsed->card = 0;
                parsed->device = 3;
                break;
            case 0x40:
                parsed->card = 0;
                parsed->device = 4;
                break;
            case 0xE0:
                parsed->card = 1;
                parsed->device = 0;
                break;
            case 0xF0:
                parsed->card = 0;
                parsed->device = 5;
                break;
            default:
                ret = -1;
                break;
            }
        }
        if (ret == 0) {
            switch (options & 0xF00) {
            case 0x000: parsed->voices = 1; break;
            case 0x100: parsed->voices = 2; break;
            case 0x200: parsed->voices = 3; break;
            case 0x300: parsed->voices = 4; break;
            case 0x400: parsed->voices = 5; break;
            case 0x500: parsed->voices = 6; break;
            case 0x600: parsed->voices = 7; break;
            case 0x700: parsed->voices = 8; break;
            case 0x800: parsed->voices = 9; break;
            case 0x900: parsed->voices = 10; break;
            case 0xA00: parsed->voices = 11; break;
            case 0xB00: parsed->voices = 12; break;
            case 0xC00: parsed->voices = 13; break;
            case 0xD00: parsed->voices = 14; break;
            case 0xE00: parsed->voices = 15; break;
            case 0xF00: parsed->voices = 16; break;
            default: ret = -1; break;
            }
        }
        if (ret == 0) {
            switch (options & 0xF000) {
            case 0x0000:
                parsed->interleave = 1;
                break;
            case 0x1000:
                parsed->interleave = 0;
                break;
            default:
                ret = -1;
                break;
            }
        }
    }
    return ret;
}

static int CheckVersion(unsigned int version)
{
    int ret = 0;

    if (version == 0 || ((version >> 16) & 0xFF) != 1 || ((version >> 8) & 0xFF) != 0)
        ret = -1;
    return ret;
}

int StarRec_PAL_AudioIn_Open(void **handle, unsigned int options, int rate, unsigned int maxFrames,
                             unsigned int frames, StarRec_PAL_AudioInCallback callback, void *ctx)
{
    int ret = AUDIO_OK;
    AudioIn *in;
    int endian;
    snd_pcm_channel_params_t params;
    snd_pcm_channel_setup_t setup;
    snd_mixer_group_t group;
    AudioOptions parsed;

    if (handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (callback == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (options & 0xFFFF0000) {
        ret = AUDIO_ERR_DEVICE_ID;
    } else if (frames == 0) {
        ret = AUDIO_ERR_PACKAGE_SIZE;
    } else if (frames > maxFrames) {
        ret = AUDIO_ERR_BUFFER_SIZE;
    } else if (rate == 0) {
        ret = AUDIO_ERR_SAMPLE_RATE;
    } else {
        *handle = NULL;
        if (ParseAudioOptions(options, &parsed) == 0) {
            in = internStarRec_PAL_calloc(1, sizeof(AudioIn) + frames * parsed.voices * sizeof(short));
            if (parsed.voices == 3) {
                ret = AUDIO_ERR_INTERNAL;
            } else if (in != NULL) {
                in->state = AUDIOIN_STOPPED;
                in->errorLine = 0;
                in->callback = callback;
                in->ctx = ctx;
                in->frames = frames;
                if (ParseAudioOptions(options, &in->options) != 0) {
                    ret = AUDIO_ERR_INTERNAL;
                } else if (snd_pcm_open(&in->handle, in->options.card, in->options.device, SND_PCM_OPEN_CAPTURE) == 0) {
                    StarRec_PAL_memset(&in->info, 0, sizeof(in->info));
                    in->info.channel = SND_PCM_CHANNEL_CAPTURE;
                    if (snd_pcm_plugin_info(in->handle, &in->info) == 0) {
                        if (rate >= in->info.min_rate && rate <= in->info.max_rate) {
                            in->bufferSize = frames * in->options.voices * sizeof(short);
                            endian = StarRec_PAL_GetEndianess();
                            StarRec_PAL_memset(&params, 0, sizeof(params));
                            params.mode = SND_PCM_MODE_BLOCK;
                            params.channel = SND_PCM_CHANNEL_CAPTURE;
                            params.buf.block.frag_size = in->bufferSize;
                            params.start_mode = SND_PCM_START_DATA;
                            params.stop_mode = SND_PCM_STOP_STOP;
                            params.buf.block.frags_max = 1;
                            params.buf.block.frags_min = 1;
                            params.format.interleave = in->options.interleave;
                            params.format.rate = rate;
                            params.format.voices = in->options.voices;
                            if (in->options.voices == 1 || in->options.interleave == 1)
                                params.format.interleave = 1;
                            else
                                params.format.interleave = 0;
                            params.format.special = 0x201;
                            if (endian == 0)
                                params.format.format = SND_PCM_SFMT_S16_LE;
                            else
                                params.format.format = SND_PCM_SFMT_S16_BE;
                            if (snd_pcm_plugin_params(in->handle, &params) != 0
                                || snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE) != 0) {
                                ret = AUDIO_ERR_INTERNAL;
                            } else {
                                StarRec_PAL_memset(&setup, 0, sizeof(setup));
                                StarRec_PAL_memset(&group, 0, sizeof(group));
                                setup.channel = SND_PCM_CHANNEL_CAPTURE;
                                setup.mixer_gid = &group;
                                if (snd_pcm_plugin_setup(in->handle, &setup) != 0) {
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (StarRec_PAL_SemaInit(&in->dataSema, 0) != 0) {
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if (StarRec_PAL_MutexInit(&in->mutex) == 0) {
                                    if (StarRec_PAL_SemaInit(&in->stopSema, 0) == 0) {
                                        if (StarRec_PAL_ThreadInit(&in->thread, "AudioIn_Thread", 3) == 0) {
                                            if (StarRec_PAL_ThreadCreate(in->thread, AudioIn_Thread, in) == 0) {
                                                *handle = in;
                                            } else {
                                                StarRec_PAL_SemaDeInit(&in->dataSema);
                                                StarRec_PAL_MutexDeInit(&in->mutex);
                                                StarRec_PAL_SemaDeInit(&in->stopSema);
                                                ret = AUDIO_ERR_INTERNAL;
                                            }
                                        } else {
                                            StarRec_PAL_SemaDeInit(&in->dataSema);
                                            StarRec_PAL_MutexDeInit(&in->mutex);
                                            StarRec_PAL_SemaDeInit(&in->stopSema);
                                            ret = AUDIO_ERR_INTERNAL;
                                        }
                                    } else {
                                        StarRec_PAL_SemaDeInit(&in->dataSema);
                                        StarRec_PAL_MutexDeInit(&in->mutex);
                                        ret = AUDIO_ERR_INTERNAL;
                                    }
                                } else {
                                    StarRec_PAL_SemaDeInit(&in->dataSema);
                                    ret = AUDIO_ERR_INTERNAL;
                                }
                            }
                        } else {
                            ret = AUDIO_ERR_SAMPLE_RATE;
                        }
                    } else {
                        ret = AUDIO_ERR_INTERNAL;
                    }
                    if (ret != AUDIO_OK)
                        snd_pcm_close(in->handle);
                } else {
                    ret = AUDIO_ERR_OPEN;
                }
            } else {
                ret = AUDIO_ERR_INTERNAL;
            }
            if (ret != AUDIO_OK && in != NULL)
                internStarRec_PAL_free(in);
        } else {
            ret = AUDIO_ERR_INTERNAL;
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

int StarRec_PAL_AudioIn_Start(void *handle)
{
    AudioIn *in = handle;
    int ret = AUDIO_OK;

    if (in == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (in->errorLine != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else if (in->state == AUDIOIN_RUNNING) {
    } else if (in->state != AUDIOIN_STOPPED) {
        ret = AUDIO_ERR_START;
    } else {
        in->state = AUDIOIN_RUNNING;
        if (StarRec_PAL_SemaSignal(in->dataSema) != 0)
            ret = AUDIO_ERR_INTERNAL;
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

int StarRec_PAL_AudioIn_Stop(void *handle)
{
    AudioIn *in = handle;
    int ret = AUDIO_OK;

    if (in == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (in->state == AUDIOIN_STOPPED) {
    } else if (in->state != AUDIOIN_RUNNING) {
        ret = AUDIO_ERR_STOP;
    } else if (in->errorLine != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else if (StarRec_PAL_MutexWait(in->mutex) != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else {
        in->state = AUDIOIN_STOPPED;
        in->errorLine = 0;
        if (StarRec_PAL_MutexSignal(in->mutex) != 0 || StarRec_PAL_SemaWait(in->stopSema) != 0)
            ret = AUDIO_ERR_INTERNAL;
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

int StarRec_PAL_AudioIn_Close(void **handle)
{
    AudioIn *in;
    int ret = AUDIO_OK;
    int err;

    if (handle == NULL || *handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if ((in = *handle)->state != AUDIOIN_STOPPED) {
        ret = AUDIO_ERR_CLOSE;
    } else if (in->errorLine != 0 || StarRec_PAL_MutexWait(in->mutex) != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else {
        in->state = AUDIOIN_CLOSED;
        if (StarRec_PAL_MutexSignal(in->mutex) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_SemaSignal(in->dataSema) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_ThreadWait(in->thread, 0) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_ThreadDeInit(&in->thread) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_SemaDeInit(&in->dataSema) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_MutexDeInit(&in->mutex) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_SemaDeInit(&in->stopSema) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if ((err = snd_pcm_close(in->handle)) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else {
            internStarRec_PAL_free(in);
            *handle = NULL;
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

const char *StarRec_PAL_AudioIn_GetErrorText(unsigned int error)
{
    const char *text = "Invalid error code.";

    switch (error) {
    case AUDIO_OK:
        text = "No Error.";
        break;
    case AUDIO_ERR_PARAM:
        text = "One or more parameter to the function are invalid.";
        break;
    case AUDIO_ERR_INTERNAL:
        text = "An internal error occurred.";
        break;
    case AUDIO_ERR_DEVICE_ID:
        text = "The device identifier of the audio device is invalid.";
        break;
    case AUDIO_ERR_SAMPLE_RATE:
        text = "The sample rate is not supported from audio device.";
        break;
    case AUDIO_ERR_BUFFER_SIZE:
        text = "The audio device buffer size is not supported.";
        break;
    case AUDIO_ERR_PACKAGE_SIZE:
        text = "The audio package size is not valid.";
        break;
    case AUDIO_ERR_OPEN:
        text = "An error occurred while opening the audio device.";
        break;
    case AUDIO_ERR_CLEAR:
        text = "An error occurred while clearing the audio device buffer.";
        break;
    case AUDIO_ERR_START:
        text = "An error occurred while starting the audio device.";
        break;
    case AUDIO_ERR_READ:
        text = "An error occurred while reading from the audio device.";
        break;
    case AUDIO_ERR_STOP:
        text = "An error occurred while stopping the audio device.";
        break;
    case AUDIO_ERR_CLOSE:
        text = "An error occurred while closing the audio device.";
        break;
    }
    return text;
}

int StarRec_PAL_AudioOut_Open(void **handle, unsigned int options, int rate, unsigned int maxPackets,
                              unsigned int frames)
{
    int ret = AUDIO_OK;
    AudioOut *out;
    unsigned int voices;
    int endian;
    int err;
    snd_pcm_channel_params_t params;
    snd_pcm_channel_setup_t setup;
    snd_mixer_group_t group;

    if (handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (options & 0xFFFF0000) {
        ret = AUDIO_ERR_DEVICE_ID;
    } else if (rate == 0) {
        ret = AUDIO_ERR_SAMPLE_RATE;
    } else if (maxPackets == 0) {
        ret = AUDIO_ERR_BUFFER_SIZE;
    } else if (maxPackets * frames == 0) {
        ret = AUDIO_ERR_BUFFER_SIZE;
    } else {
        {
            *handle = NULL;
            StarRec_PAL_memset(silence, 0, 256);
            maxPackets++;
            out = internStarRec_PAL_calloc(1, sizeof(AudioOut) + maxPackets * sizeof(AudioPacket));
            if (out != NULL) {
                if (ParseAudioOptions(options, &out->options) == 0) {
                    out->state = AUDIOOUT_IDLE;
                    out->queueSize = maxPackets;
                    out->frames = frames;
                    out->current = -1;
                    out->pending = 0;
                    out->error = 0;
                    out->head = 0;
                    out->tail = 0;
                    out->endOfStream = 0;
                    voices = out->options.voices;
                    if ((err = snd_pcm_open(&out->handle, out->options.card, out->options.device, SND_PCM_OPEN_PLAYBACK)) == 0) {
                        StarRec_PAL_memset(&out->info, 0, sizeof(out->info));
                        out->info.channel = SND_PCM_CHANNEL_PLAYBACK;
                        if ((err = snd_pcm_plugin_info(out->handle, &out->info)) == 0) {
                            if (rate >= out->info.min_rate && rate <= out->info.max_rate) {
                                out->bufferSize = frames * voices * sizeof(short);
                                endian = StarRec_PAL_GetEndianess();
                                StarRec_PAL_memset(&params, 0, sizeof(params));
                                params.mode = SND_PCM_MODE_BLOCK;
                                params.channel = SND_PCM_CHANNEL_PLAYBACK;
                                params.start_mode = SND_PCM_START_FULL;
                                params.stop_mode = SND_PCM_STOP_STOP;
                                params.buf.block.frag_size = out->bufferSize;
                                params.buf.block.frags_max = 1;
                                params.buf.block.frags_min = 1;
                                if (voices == 1 || out->options.interleave == 1)
                                    params.format.interleave = 1;
                                else
                                    params.format.interleave = 0;
                                params.format.rate = rate;
                                params.format.voices = voices;
                                params.format.special = 0x201;
                                if (endian == 0)
                                    params.format.format = SND_PCM_SFMT_S16_LE;
                                else
                                    params.format.format = SND_PCM_SFMT_S16_BE;
                                if (snd_pcm_plugin_set_disable(out->handle, PLUGIN_DISABLE_MMAP) < 0
                                    || snd_pcm_plugin_params(out->handle, &params) != 0) {
                                    ret = AUDIO_ERR_INTERNAL;
                                } else if ((err = snd_pcm_plugin_prepare(out->handle, SND_PCM_CHANNEL_PLAYBACK)) != 0) {
                                    ret = AUDIOOUT_ERR_OPEN;
                                } else {
                                    StarRec_PAL_memset(&setup, 0, sizeof(setup));
                                    StarRec_PAL_memset(&group, 0, sizeof(group));
                                    setup.channel = err;
                                    setup.mixer_gid = &group;
                                    if (snd_pcm_plugin_setup(out->handle, &setup) < 0) {
                                        ret = AUDIO_ERR_INTERNAL;
                                    } else {
                                        out->fragSize = setup.buf.block.frag_size;
                                        if (StarRec_PAL_SemaInit(&out->dataSema, 0) != 0) {
                                            ret = AUDIO_ERR_INTERNAL;
                                        } else if (StarRec_PAL_MutexInit(&out->mutex) != 0) {
                                            StarRec_PAL_SemaDeInit(&out->dataSema);
                                            ret = AUDIO_ERR_INTERNAL;
                                        } else if (StarRec_PAL_SemaInit(&out->stopSema, 0) != 0) {
                                            StarRec_PAL_SemaDeInit(&out->dataSema);
                                            StarRec_PAL_MutexDeInit(&out->mutex);
                                            ret = AUDIO_ERR_INTERNAL;
                                        } else if (StarRec_PAL_ThreadInit(&out->thread, "AudioOut_Thread", 4) != 0) {
                                            StarRec_PAL_SemaDeInit(&out->dataSema);
                                            StarRec_PAL_MutexDeInit(&out->mutex);
                                            StarRec_PAL_SemaDeInit(&out->stopSema);
                                            ret = AUDIO_ERR_INTERNAL;
                                        } else if (StarRec_PAL_ThreadCreate(out->thread, AudioOut_Thread, out) != 0) {
                                            StarRec_PAL_SemaDeInit(&out->dataSema);
                                            StarRec_PAL_MutexDeInit(&out->mutex);
                                            StarRec_PAL_SemaDeInit(&out->stopSema);
                                            ret = AUDIO_ERR_INTERNAL;
                                        } else {
                                            *handle = out;
                                        }
                                    }
                                }
                            } else {
                                ret = AUDIO_ERR_SAMPLE_RATE;
                            }
                        } else {
                            ret = AUDIO_ERR_INTERNAL;
                        }
                        if (ret != AUDIO_OK)
                            snd_pcm_close(out->handle);
                    } else {
                        ret = AUDIOOUT_ERR_OPEN;
                    }
                } else {
                    ret = AUDIO_ERR_INTERNAL;
                }
                if (ret != AUDIO_OK)
                    internStarRec_PAL_free(out);
            } else {
                ret = AUDIO_ERR_INTERNAL;
            }
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return ret;
}

static inline int AudioOut_AddPacket(AudioOut *out, void *data, int frames, StarRec_PAL_AudioOutCallback done,
                                     void *ctx)
{
    int ok = 1;
    unsigned int index = out->tail % out->queueSize;
    AudioPacket *packet;

    if (out == NULL || data == NULL || done == NULL) {
        ok = 0;
    } else if (index == out->current) {
        ok = 0;
    } else if ((index + 1) % out->queueSize == out->current) {
        ok = 0;
    } else if (frames * 2 > out->fragSize) {
        ok = 0;
    } else {
        packet = out->queue;
        packet += index;
        packet->data = data;
        packet->frames = frames;
        packet->done = done;
        packet->ctx = ctx;
        out->tail = (index + 1) % out->queueSize;
        if (out->current == -1)
            out->current = 0;
    }
    if (!ok)
        return 0;
    return ok;
}

int StarRec_PAL_AudioOut_Write(AudioOut *out, void *data, unsigned int frames, StarRec_PAL_AudioOutCallback done,
                               void *ctx)
{
    int ret = AUDIO_OK;
    int state;

    if (out == NULL || data == NULL || done == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (frames == 0) {
        ret = AUDIOOUT_ERR_PACKAGE_SIZE;
    } else {
        state = out->state;
        if ((state < AUDIOOUT_IDLE || state > AUDIOOUT_PLAYING) && state != AUDIOOUT_FLUSHING) {
            ret = AUDIOOUT_ERR_WRITE;
        } else if (out->error != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (out->tail >= out->queueSize) {
            ret = AUDIOOUT_ERR_QUEUE_FULL;
        } else if (frames > out->frames * out->options.voices) {
            ret = AUDIOOUT_ERR_PACKAGE_SIZE;
        } else if (StarRec_PAL_MutexWait(out->mutex) != 0) {
            StarRec_PAL_MutexSignal(out->mutex);
            ret = AUDIO_ERR_INTERNAL;
        } else {
            if (!AudioOut_AddPacket(out, data, frames, done, ctx))
                ret = AUDIO_ERR_INTERNAL;
            if (StarRec_PAL_MutexSignal(out->mutex) != 0) {
                ret = AUDIO_ERR_INTERNAL;
            } else {
                out->state = AUDIOOUT_PLAYING;
                if (StarRec_PAL_SemaSignal(out->dataSema) != 0)
                    ret = AUDIO_ERR_INTERNAL;
            }
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

int StarRec_PAL_AudioOut_EndOfStream(void *handle)
{
    AudioOut *out = handle;
    int ret = AUDIO_OK;

    out->endOfStream = 1;
    if (StarRec_PAL_SemaSignal(out->dataSema) != 0)
        ret = AUDIO_ERR_INTERNAL;
    return ret;
}

int StarRec_PAL_AudioOut_Abort(void *handle)
{
    AudioOut *out = handle;
    register int ret asm("r9") = AUDIO_OK;

    if (out == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (StarRec_PAL_MutexWait(out->mutex) != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else if (out->error != 0) {
        StarRec_PAL_MutexSignal(out->mutex);
        ret = AUDIO_ERR_INTERNAL;
    } else if (out->state == AUDIOOUT_IDLE) {
        ret = AUDIO_OK;
        StarRec_PAL_MutexSignal(out->mutex);
    } else {
        out->state = AUDIOOUT_ABORTING;
        out->error = ret;
        if (StarRec_PAL_MutexSignal(out->mutex) != 0)
            ret = AUDIO_ERR_INTERNAL;
        if (StarRec_PAL_SemaSignal(out->dataSema) != 0)
            ret = AUDIO_ERR_INTERNAL;
        if (StarRec_PAL_SemaWait(out->stopSema) != 0)
            ret = AUDIO_ERR_INTERNAL;
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

int StarRec_PAL_AudioOut_Close(void **handle)
{
    AudioOut *out;
    int ret = AUDIO_OK;
    register int count asm("r8");
    register int err asm("r13");
    snd_pcm_channel_status_t *status;

    if (handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (*handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if ((out = *handle)->state != AUDIOOUT_IDLE) {
        ret = AUDIOOUT_ERR_CLOSE;
    } else if (out->error != 0 || StarRec_PAL_MutexWait(out->mutex) != 0) {
        ret = AUDIO_ERR_INTERNAL;
    } else {
        out->state = AUDIOOUT_CLOSED;
        if (StarRec_PAL_MutexSignal(out->mutex) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_SemaSignal(out->dataSema) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_ThreadWait(out->thread, 0) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_ThreadDeInit(&out->thread) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_SemaDeInit(&out->dataSema) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (StarRec_PAL_MutexDeInit(&out->mutex) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if ((err = StarRec_PAL_SemaDeInit(&out->stopSema)) != 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if (snd_pcm_plugin_flush(out->handle, SND_PCM_CHANNEL_PLAYBACK) < 0) {
            ret = AUDIO_ERR_INTERNAL;
        } else if ((status = internStarRec_PAL_calloc(1, sizeof(snd_pcm_channel_status_t))) == NULL) {
            ret = AUDIO_ERR_INTERNAL;
        } else {
            StarRec_PAL_memset(status, 0, sizeof(int));
            status->channel = err;
            if (snd_pcm_plugin_status(out->handle, status) != 0) {
                internStarRec_PAL_free(status);
                ret = AUDIO_ERR_INTERNAL;
            } else {
                count = status->count;
                internStarRec_PAL_free(status);
                if (count > 0 || (count = snd_pcm_close(out->handle)) != 0) {
                    ret = AUDIO_ERR_INTERNAL;
                } else {
                    internStarRec_PAL_free(out);
                    *handle = (void *)count;
                }
            }
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return AUDIO_OK;
}

const char *StarRec_PAL_AudioOut_GetErrorText(unsigned int error)
{
    const char *text = "Invalid error code.";

    switch (error) {
    case AUDIO_OK:
        text = "No error occured.";
        break;
    case AUDIO_ERR_PARAM:
        text = "One or more parameter to the function are invalid.";
        break;
    case AUDIO_ERR_INTERNAL:
        text = "An internal error occurred.";
        break;
    case AUDIO_ERR_DEVICE_ID:
        text = "The device identifier of the audio device is invalid.";
        break;
    case AUDIO_ERR_SAMPLE_RATE:
        text = "The sample rate is not supported from audio device.";
        break;
    case AUDIO_ERR_BUFFER_SIZE:
        text = "The size of audio device buffer ( uMaxNumberFrames * uMaxSizeFrame ) is not supported.";
        break;
    case AUDIOOUT_ERR_OPEN:
        text = "An error occurred while opening the audio device.";
        break;
    case AUDIOOUT_ERR_WRITE:
        text = "An error occurred while writing to the audio device buffer.";
        break;
    case AUDIOOUT_ERR_PACKAGE_SIZE:
        text = "The size of the audio package is invalid.";
        break;
    case AUDIOOUT_ERR_STOP:
        text = "An error occurred while stopping the audio device.";
        break;
    case AUDIOOUT_ERR_CLEAR:
        text = "An error occurred while clearing the audio device buffer.";
        break;
    case AUDIOOUT_ERR_CLOSE:
        text = "An error occurred while closing the audio device.";
        break;
    case AUDIOOUT_ERR_QUEUE_FULL:
        text = "An error occured because maximum number packages reached.";
        break;
    }
    return text;
}

static int ParseDeviceName(const char *name, AudioDevice *device)
{
    int ret = 0;
    int number;

    if (name == NULL) {
        ret = -1;
    } else if (*name == '\0') {
        ret = -1;
    } else if (device == NULL) {
        ret = -1;
    } else {
        number = StarRec_PAL_atoi32(name);
        if (number == 0 && *name != '0') {
            ret = -1;
        } else {
            switch (number) {
            case 0:
                device->card = 0;
                device->device = 0;
                break;
            case 1:
                device->card = 0;
                device->device = 1;
                break;
            case 2:
                device->card = 0;
                device->device = 2;
                break;
            case 3:
            case 12:
                device->card = 0;
                device->device = 3;
                break;
            case 4:
            case 13:
                device->card = 0;
                device->device = 4;
                break;
            case 14:
                device->card = 1;
                device->device = 0;
                break;
            case 15:
                device->card = 0;
                device->device = 5;
                break;
            default:
                ret = -1;
                break;
            }
        }
    }
    return ret;
}

int StarRec_PAL_AudioOut_Open_Device(void **handle, StarRec_PAL_AudioDeviceParam *param)
{
    int endian;
    int ret = AUDIO_OK;
    const char *prefix = "ADN_";
    AudioOut *out;
    int err;
    int res;
    int named = 0;
    const char *p;
    snd_pcm_channel_params_t params;
    snd_pcm_channel_setup_t setup;
    snd_mixer_group_t group;

    if (handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (param == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->format != 0) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->voices == 0) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->rate == 0) {
        ret = AUDIO_ERR_SAMPLE_RATE;
    } else if (param->maxPackets == 0) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->nonInterleaved > 1) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->frames == 0) {
        ret = AUDIO_ERR_PARAM;
    } else if ((err = CheckVersion(param->version)) != 0) {
        ret = AUDIO_ERR_VERSION;
    } else if (param->name == NULL || *param->name == '\0') {
        ret = AUDIO_ERR_PARAM;
    } else {
        *handle = NULL;
        StarRec_PAL_memset(silence, 0, 256);
        param->maxPackets++;
        out = internStarRec_PAL_calloc(1, sizeof(AudioOut) + param->maxPackets * sizeof(AudioPacket));
        if (out != NULL) {
            out->state = AUDIOOUT_IDLE;
            out->queueSize = param->maxPackets;
            out->frames = param->frames;
            out->options.voices = param->voices;
            out->options.format = param->format;
            out->options.interleave = param->nonInterleaved == 0;
            out->error = err;
            out->pending = err;
            out->current = -1;
            out->head = err;
            out->tail = err;
            out->endOfStream = err;
            for (p = param->name; *p != '\0' && named == 0; p++) {
                if ((unsigned char)(*p - '0') > 9)
                    named = 1;
            }
            if (named == 1) {
                if (StarRec_PAL_strncmp(param->name, prefix, 4) == 0)
                    param->name += 4;
                res = snd_pcm_open_name(&out->handle, param->name, SND_PCM_OPEN_PLAYBACK);
            } else if ((res = ParseDeviceName(param->name, &out->device)) != 0) {
                ret = AUDIO_ERR_INTERNAL;
            } else {
                out->options.card = out->device.card;
                out->options.device = out->device.device;
                res = snd_pcm_open(&out->handle, out->options.card, out->options.device, SND_PCM_OPEN_PLAYBACK);
            }
            if (res == 0) {
                StarRec_PAL_memset(&out->info, 0, sizeof(out->info));
                out->info.channel = res;
                if ((res = snd_pcm_plugin_info(out->handle, &out->info)) == 0) {
                  if (param->rate >= out->info.min_rate && param->rate <= out->info.max_rate) {
                    out->bufferSize = out->frames * out->options.voices * sizeof(short);
                    endian = StarRec_PAL_GetEndianess();
                    StarRec_PAL_memset(&params, 0, sizeof(params));
                    params.channel = res;
                    params.mode = SND_PCM_MODE_BLOCK;
                    params.start_mode = SND_PCM_START_FULL;
                    params.stop_mode = SND_PCM_STOP_STOP;
                    params.buf.block.frag_size = out->bufferSize;
                    params.buf.block.frags_max = 1;
                    params.buf.block.frags_min = 1;
                    if (out->options.voices == 1 || out->options.interleave == 1)
                        params.format.interleave = 1;
                    else
                        params.format.interleave = 0;
                    params.format.rate = param->rate;
                    params.format.voices = out->options.voices;
                    params.format.special = 0x201;
                    if (endian == 0)
                        params.format.format = SND_PCM_SFMT_S16_LE;
                    else
                        params.format.format = SND_PCM_SFMT_S16_BE;
                    if (snd_pcm_plugin_set_disable(out->handle, PLUGIN_DISABLE_MMAP) < 0
                        || snd_pcm_plugin_params(out->handle, &params) != 0) {
                        ret = AUDIO_ERR_INTERNAL;
                    } else if ((res = snd_pcm_plugin_prepare(out->handle, SND_PCM_CHANNEL_PLAYBACK)) != 0) {
                        ret = AUDIOOUT_ERR_OPEN;
                    } else {
                        StarRec_PAL_memset(&setup, 0, sizeof(setup));
                        StarRec_PAL_memset(&group, 0, sizeof(group));
                        setup.channel = res;
                        setup.mixer_gid = &group;
                        if (snd_pcm_plugin_setup(out->handle, &setup) < 0) {
                            ret = AUDIO_ERR_INTERNAL;
                        } else {
                            out->fragSize = setup.buf.block.frag_size;
                            if (StarRec_PAL_SemaInit(&out->dataSema, 0) != 0) {
                                ret = AUDIO_ERR_INTERNAL;
                            } else if (StarRec_PAL_MutexInit(&out->mutex) != 0) {
                                StarRec_PAL_SemaDeInit(&out->dataSema);
                                ret = AUDIO_ERR_INTERNAL;
                            } else if (StarRec_PAL_SemaInit(&out->stopSema, 0) != 0) {
                                StarRec_PAL_SemaDeInit(&out->dataSema);
                                StarRec_PAL_MutexDeInit(&out->mutex);
                                ret = AUDIO_ERR_INTERNAL;
                            } else if (StarRec_PAL_ThreadInit(&out->thread, "AudioOut_Thread", 4) != 0) {
                                StarRec_PAL_SemaDeInit(&out->dataSema);
                                StarRec_PAL_MutexDeInit(&out->mutex);
                                StarRec_PAL_SemaDeInit(&out->stopSema);
                                ret = AUDIO_ERR_INTERNAL;
                            } else if (StarRec_PAL_ThreadCreate(out->thread, AudioOut_Thread, out) != 0) {
                                StarRec_PAL_SemaDeInit(&out->dataSema);
                                StarRec_PAL_MutexDeInit(&out->mutex);
                                StarRec_PAL_SemaDeInit(&out->stopSema);
                                ret = AUDIO_ERR_INTERNAL;
                            } else {
                                *handle = out;
                            }
                        }
                    }
                  } else {
                    ret = AUDIO_ERR_SAMPLE_RATE;
                  }
                } else {
                    ret = AUDIO_ERR_INTERNAL;
                }
                if (ret != AUDIO_OK)
                    snd_pcm_close(out->handle);
            } else {
                ret = AUDIOOUT_ERR_OPEN;
            }
            if (ret != AUDIO_OK)
                internStarRec_PAL_free(out);
        } else {
            ret = AUDIO_ERR_INTERNAL;
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return ret;
}

int StarRec_PAL_AudioIn_Open_Device(void **handle, StarRec_PAL_AudioDeviceParam *param)
{
    int endian;
    int ret = AUDIO_OK;
    const char *prefix = "ADN_";
    int named = 0;
    AudioIn *in;
    unsigned int voices;
    unsigned int frames;
    int err;
    int res;
    const char *p;
    snd_pcm_channel_params_t params;
    snd_pcm_channel_setup_t setup;
    snd_mixer_group_t group;

    if (handle == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (param == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->format != 0) {
        ret = AUDIO_ERR_PARAM;
    } else if ((voices = param->voices) == 0) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->nonInterleaved > 1) {
        ret = AUDIO_ERR_PARAM;
    } else if (param->callback == NULL) {
        ret = AUDIO_ERR_PARAM;
    } else if ((frames = param->frames) == 0) {
        ret = AUDIO_ERR_PACKAGE_SIZE;
    } else if (frames > param->maxPackets) {
        ret = AUDIO_ERR_BUFFER_SIZE;
    } else if (param->rate == 0) {
        ret = AUDIO_ERR_SAMPLE_RATE;
    } else if ((err = CheckVersion(param->version)) != 0) {
        ret = AUDIO_ERR_VERSION;
    } else if (param->name == NULL || *param->name == '\0') {
        ret = AUDIO_ERR_PARAM;
    } else {
        *handle = NULL;
        in = internStarRec_PAL_calloc(1, sizeof(AudioIn) + frames * voices * sizeof(short));
        if (in != NULL) {
            in->options.voices = param->voices;
            in->options.format = param->format;
            in->options.interleave = param->nonInterleaved == 0;
            in->errorLine = err;
            in->state = AUDIOIN_STOPPED;
            in->callback = param->callback;
            in->ctx = param->ctx;
            in->frames = param->frames;
            for (p = param->name; *p != '\0' && named == 0; p++) {
                if ((unsigned char)(*p - '0') > 9)
                    named = 1;
            }
            if (named == 1) {
                if (StarRec_PAL_strncmp(param->name, prefix, 4) == 0)
                    param->name += 4;
                res = snd_pcm_open_name(&in->handle, param->name, SND_PCM_OPEN_CAPTURE);
            } else if ((res = ParseDeviceName(param->name, &in->device)) != 0) {
                ret = AUDIO_ERR_INTERNAL;
            } else {
                in->options.card = in->device.card;
                in->options.device = in->device.device;
                res = snd_pcm_open(&in->handle, in->options.card, in->options.device, SND_PCM_OPEN_CAPTURE);
            }
            if (res == 0) {
                StarRec_PAL_memset(&in->info, 0, sizeof(in->info));
                in->info.channel = SND_PCM_CHANNEL_CAPTURE;
                if (snd_pcm_plugin_info(in->handle, &in->info) == 0) {
                  if (param->rate >= in->info.min_rate && param->rate <= in->info.max_rate) {
                    in->bufferSize = in->frames * in->options.voices * sizeof(short);
                    endian = StarRec_PAL_GetEndianess();
                    StarRec_PAL_memset(&params, 0, sizeof(params));
                    params.mode = SND_PCM_MODE_BLOCK;
                    params.channel = SND_PCM_CHANNEL_CAPTURE;
                    params.buf.block.frag_size = in->bufferSize;
                    params.start_mode = SND_PCM_START_DATA;
                    params.stop_mode = SND_PCM_STOP_STOP;
                    params.buf.block.frags_max = 1;
                    params.buf.block.frags_min = 1;
                    params.format.interleave = in->options.interleave;
                    params.format.rate = param->rate;
                    params.format.voices = in->options.voices;
                    if (in->options.voices == 1 || in->options.interleave == 1)
                        params.format.interleave = 1;
                    else
                        params.format.interleave = 0;
                    params.format.special = 0x201;
                    if (endian == 0)
                        params.format.format = SND_PCM_SFMT_S16_LE;
                    else
                        params.format.format = SND_PCM_SFMT_S16_BE;
                    if (snd_pcm_plugin_params(in->handle, &params) != 0
                        || snd_pcm_plugin_prepare(in->handle, SND_PCM_CHANNEL_CAPTURE) != 0) {
                        ret = AUDIO_ERR_INTERNAL;
                    } else {
                        StarRec_PAL_memset(&setup, 0, sizeof(setup));
                        StarRec_PAL_memset(&group, 0, sizeof(group));
                        setup.channel = SND_PCM_CHANNEL_CAPTURE;
                        setup.mixer_gid = &group;
                        if (snd_pcm_plugin_setup(in->handle, &setup) != 0) {
                            ret = AUDIO_ERR_INTERNAL;
                        } else if (StarRec_PAL_SemaInit(&in->dataSema, 0) != 0) {
                            ret = AUDIO_ERR_INTERNAL;
                        } else if (StarRec_PAL_MutexInit(&in->mutex) == 0) {
                            if (StarRec_PAL_SemaInit(&in->stopSema, 0) == 0) {
                                if (StarRec_PAL_ThreadInit(&in->thread, "AudioIn_Thread", 3) == 0) {
                                    if (StarRec_PAL_ThreadCreate(in->thread, AudioIn_Thread, in) == 0) {
                                        *handle = in;
                                    } else {
                                        StarRec_PAL_SemaDeInit(&in->dataSema);
                                        StarRec_PAL_MutexDeInit(&in->mutex);
                                        StarRec_PAL_SemaDeInit(&in->stopSema);
                                        ret = AUDIO_ERR_INTERNAL;
                                    }
                                } else {
                                    StarRec_PAL_SemaDeInit(&in->dataSema);
                                    StarRec_PAL_MutexDeInit(&in->mutex);
                                    StarRec_PAL_SemaDeInit(&in->stopSema);
                                    ret = AUDIO_ERR_INTERNAL;
                                }
                            } else {
                                StarRec_PAL_SemaDeInit(&in->dataSema);
                                StarRec_PAL_MutexDeInit(&in->mutex);
                                ret = AUDIO_ERR_INTERNAL;
                            }
                        } else {
                            StarRec_PAL_SemaDeInit(&in->dataSema);
                            ret = AUDIO_ERR_INTERNAL;
                        }
                    }
                  } else {
                    ret = AUDIO_ERR_SAMPLE_RATE;
                  }
                } else {
                    ret = AUDIO_ERR_INTERNAL;
                }
                if (ret != AUDIO_OK)
                    snd_pcm_close(in->handle);
            } else {
                ret = AUDIO_ERR_OPEN;
            }
            if (ret != AUDIO_OK)
                internStarRec_PAL_free(in);
        } else {
            ret = AUDIO_ERR_INTERNAL;
        }
    }
    if (ret != AUDIO_OK)
        return ret;
    return ret;
}
