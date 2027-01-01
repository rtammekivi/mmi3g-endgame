#include "mixer/av_mixer.h"

#define FOREVER ((unsigned)-1)
#define CACHE_LINE 128
#define CODEC_AV_MIXER 0xb00
#define COMMAND_QUEUE_LENGTH 10
#define SAMPLES_PER_FRAME 512u
#define PTS_PER_SAMPLE (90000.0 / 44100.0)
#define PTS_PER_MILLISECOND 90
#define QUE_empty(queue) ((queue)->next == (queue))
#ifdef IMPROVED
#define STEADY_PICTURES 30

extern unsigned video_display_waiting(void);
#endif

enum {
    AUDIO = 0,
    VIDEO = 1
};

enum {
    AUDIO_STREAM = 1,
    VIDEO_STREAM = 2
};

enum {
    MESSAGE_OPEN = 0xcb00,
    MESSAGE_CLOSE = 0xcb01,
    MESSAGE_START = 0xcb04,
    MESSAGE_FLUSH = 0xcb07,
    MESSAGE_ATTACH = 0xcb18,
    MESSAGE_SET_RATE = 0xcb19,
    MESSAGE_DETACH = 0xcb1a
};

typedef struct {
    int unknown_0;
    char *name;
} SEM_Attrs;

typedef struct {
    int priority;
    Ptr stack;
    unsigned stacksize;
    int stackseg;
    Ptr environ;
    char *name;
    int exitflag;
} TSK_Attrs;

extern int heap_system;
extern int heap_audio;
extern int heap_shared;
extern NVTIMon *pNVTIMon;
extern SEM_Attrs SEM_ATTRS;
extern TSK_Attrs TSK_ATTRS;
extern Semaphore var_8081cd84;

extern int SEM_pend(Semaphore *semaphore, unsigned timeout);
extern void SEM_post(Semaphore *semaphore);
extern Semaphore *SEM_create(int count, SEM_Attrs *attrs);
extern void fn_8097aee0(Semaphore *semaphore);
extern Ptr TSK_create(void (*function)(AvMixer *), TSK_Attrs *attrs, ...);
extern int TSK_setpri(Ptr task, int priority);
extern void fn_80978c60(Ptr task);
extern unsigned CLK_getltime(void);
extern unsigned ATM_setu(unsigned *target, unsigned value);
extern Ptr QUE_get(QueueElement *queue);
extern void QUE_put(QueueElement *queue, Ptr element);
extern void ts_cache_wbinv(void *address, unsigned size);
extern unsigned ts_interrupts_disable(void);
extern void ts_interrupts_restore(unsigned key);
extern int codec_command_queue_create(AvMixer *mixer, int length, unsigned heap);
extern int codec_command_queue_free(AvMixer *mixer, int length, unsigned heap);
extern int codec_command_get_args(AvMixer *mixer, unsigned *command, unsigned *first, unsigned *second);
extern int codec_post_command(AvCodec *codec, unsigned command, unsigned first, unsigned second);
extern int codec_send_to_host(AvMixer *mixer, unsigned type, unsigned data, unsigned size);
extern int codec_command_post(AvMixer *mixer, unsigned command, unsigned first, unsigned second);
extern void video_display_resume(void);
extern void video_display_flush(void);

AvSharedClock *av_shared_clock;

int av_shared_clock_init(void)
{
    av_shared_clock = nv_mem_calloc(heap_shared, sizeof(AvSharedClock), CACHE_LINE);
    if (av_shared_clock == 0)
        return 1;
    av_shared_clock->pts = 0;
    av_shared_clock->samples = 0;
    return 0;
}

int av_shared_clock_advance(void)
{
    av_shared_clock->samples += SAMPLES_PER_FRAME;
    av_shared_clock->pts = (unsigned long long)((float)av_shared_clock->samples * PTS_PER_SAMPLE);
    ts_cache_wbinv(av_shared_clock, sizeof(AvSharedClock));
    return 0;
}

int av_mixer_init(AvMixer **out)
{
    SEM_Attrs semaphoreAttrs = SEM_ATTRS;
    TSK_Attrs taskAttrs = TSK_ATTRS;
    AvMixer *mixer = 0;

    *out = mixer = nv_mem_calloc(heap_shared, sizeof(AvMixer), CACHE_LINE);
    if (mixer == 0)
        return 1;

    mixer->handler.handleMessage = av_mixer_message_handler;
    mixer->stopped = 1;
    mixer->audio = 0;
    mixer->video = 0;
    mixer->streams = 0;
    mixer->unknown_136 = 0;
    mixer->framesToDrop = 0;
    mixer->rate = mixer->currentRate = 0;
    mixer->unknown_252 = 0;

    semaphoreAttrs.name = "AUDIORENDERER_SEM";
    mixer->audioSemaphore = SEM_create(0, &semaphoreAttrs);
    semaphoreAttrs.name = "VIDEORENDERER_SEM";
    mixer->videoSemaphore = SEM_create(0, &semaphoreAttrs);
    semaphoreAttrs.name = "CODEC2CLOCK_SEM";
    mixer->clockSemaphore = SEM_create(0, &semaphoreAttrs);

    fn_807a0adc(mixer, AUDIO);
    fn_807a0adc(mixer, VIDEO);

    taskAttrs.stacksize = 1024;
    taskAttrs.stackseg = heap_system;
    taskAttrs.name = "TSK_AVSYNC";
    mixer->handler.task = TSK_create(av_mixer_task, &taskAttrs, mixer);
    TSK_setpri(mixer->handler.task, 11);

    mixer->handler.semaphore = mixer->clockSemaphore;
    codec_command_queue_create(mixer, COMMAND_QUEUE_LENGTH, heap_audio);
    return 0;
}

int av_mixer_exit(AvMixer *mixer)
{
    codec_command_queue_free(mixer, COMMAND_QUEUE_LENGTH, heap_audio);
    fn_80978c60(mixer->handler.task);
    fn_8097aee0(mixer->audioSemaphore);
    fn_8097aee0(mixer->videoSemaphore);
    fn_8097aee0(mixer->clockSemaphore);
    if (nv_mem_free(heap_shared, mixer, sizeof(AvMixer)))
        return 0;
    else
        return 1;
}

void av_mixer_send_reply(AvMixer *mixer, unsigned id, unsigned data, unsigned size)
{
    unsigned type = CODEC_AV_MIXER | id;

    codec_send_to_host(mixer, type, data, size);
}

int av_mixer_message_handler(MesgHandler *mesgHandler, HostMessage *message)
{
    AvMixer *mixer = (AvMixer *)mesgHandler;
    MesgHandler *codec = 0;

    ((AvMixer *)mesgHandler)->cookie = message->cookie;
    ((AvMixer *)mesgHandler)->sequence = message->sequence;

    switch (message->type) {
    case MESSAGE_OPEN:
        av_mixer_send_reply((AvMixer *)mesgHandler, 0x80, (unsigned)av_shared_clock, 8);
        return 0;
    case MESSAGE_ATTACH:
        if (codec_slot_lookup(pNVTIMon, message->value, &codec))
            return 1;
        ((AvCodec *)codec)->mixer = mixer;
        if (message->unknown_12 == AUDIO)
            mixer->audio = (AvCodec *)codec;
        else if (message->unknown_12 == VIDEO)
            mixer->video = (AvCodec *)codec;
        av_mixer_send_reply((AvMixer *)mesgHandler, 0x98, 0, 0);
        return 0;
    case MESSAGE_START:
        if (mixer->audio)
            mixer->streams |= AUDIO_STREAM;
        if (mixer->video)
            mixer->streams |= VIDEO_STREAM;
        mixer->rate = 1.0f;
        if (mixer->stopped == 1)
            av_clock_start(mixer);
        av_mixer_send_reply((AvMixer *)mesgHandler, 0x84, 0, 0);
        return 0;
    case MESSAGE_SET_RATE:
        codec_command_post((AvMixer *)mesgHandler, 25, message->value, 0);
        return 0;
    case MESSAGE_FLUSH:
#ifdef IMPROVED
        if (mixer->streams == 0) {
            av_mixer_send_reply((AvMixer *)mesgHandler, 0x87, 0, 0);
            return 0;
        }
#endif
        mixer->flushRequested = 1;
        if (mixer->audio) {
            fn_8079f6e4(mixer->audio);
            fn_8079f6b4(mixer->audio);
        }
        if (mixer->video) {
            fn_8079f6e4(mixer->video);
            fn_8079f6b4(mixer->video);
        }
        return 0;
    case MESSAGE_DETACH:
#ifdef IMPROVED
        if (message->unknown_12 != VIDEO || mixer->audio == 0)
#endif
        mixer->rate = 0.0f;
        if (codec_slot_lookup(pNVTIMon, message->value, &codec))
            return 1;
        if (message->unknown_12 == AUDIO) {
            mixer->audio = 0;
            mixer->streams ^= AUDIO_STREAM;
        } else if (message->unknown_12 == VIDEO) {
#ifdef IMPROVED
            if (mixer->audio == 0)
#endif
            av_clock_set(mixer, 0);
            video_display_resume();
            mixer->video = 0;
            mixer->streams ^= VIDEO_STREAM;
        }
        ((AvCodec *)codec)->mixer = 0;
        if (mixer->streams == 0)
            mixer->stopped = 1;
        av_mixer_send_reply((AvMixer *)mesgHandler, 0x9a, 0, 0);
        return 0;
    case MESSAGE_CLOSE:
        return 0;
    default:
        return 1;
    }
}

void av_mixer_task(AvMixer *mixer)
{
    AvMixer *handler = mixer;
    unsigned flushed = 0;
    unsigned command, first, second;

    while (1) {
        SEM_pend(mixer->clockSemaphore, FOREVER);
        while (!QUE_empty(handler->commands)) {
            codec_command_get_args(handler, &command, &first, &second);
            switch (command) {
            case 25:
                av_mixer_set_rate(mixer, first);
                av_mixer_send_reply(handler, 0x99, 0, 0);
                break;
            }
        }
        if (mixer->flushRequested == 1) {
            if (mixer->streams == (AUDIO_STREAM | VIDEO_STREAM)) {
                if (mixer->audioFlushed == 1 && mixer->videoFlushed == 1)
                    flushed = 1;
            } else if (mixer->streams == AUDIO_STREAM) {
                if (mixer->audioFlushed == 1)
                    flushed = 1;
            } else if (mixer->streams == VIDEO_STREAM) {
                if (mixer->videoFlushed == 1)
                    flushed = 1;
            }
            if (flushed == 1) {
                flushed = 0;
                mixer->flushRequested = 0;
                mixer->audioFlushed = 0;
                mixer->videoFlushed = 0;
                av_clock_start(mixer);
                av_mixer_send_reply(handler, 0x87, 0, 0);
            }
        }
    }
}

void av_mixer_set_rate(AvMixer *mixer, unsigned rate)
{
    float newRate = (float)(int)rate / 4.0;

    if (newRate > 1.0f && newRate < 2.0f)
        return;
    if (newRate == 0.0f) {
        while (mixer->rate > 0.0f && av_clock_get(mixer) < 0)
            SEM_pend(&var_8081cd84, 100);
    }
    mixer->currentRate = mixer->rate;
    mixer->previousRate = mixer->rate;
    mixer->rate = newRate;
    if (mixer->rate != 0.0f) {
        if (mixer->audio)
            fn_8079f6e4(mixer->audio);
        if (mixer->video)
            fn_8079f6e4(mixer->video);
    }
}

void fn_8079f6b4(AvCodec *codec)
{
    codec_post_command(codec, 36, 0, 0);
}

void fn_8079f6e4(AvCodec *codec)
{
    codec_post_command(codec, 37, 0, 0);
}

void av_clock_set(AvMixer *mixer, long long clock)
{
    mixer->clock = clock;
    mixer->lastTick = CLK_getltime();
}

long long av_clock_get(AvMixer *mixer)
{
    unsigned now, elapsed;
    float rate = 1.0f;

    now = CLK_getltime();
    elapsed = now - mixer->lastTick;
    mixer->lastTick = now;
    if (mixer->clock >= 0) {
        rate = mixer->currentRate;
        mixer->currentRate = mixer->rate;
    }
    mixer->clock += (long long)((float)(elapsed * PTS_PER_MILLISECOND) * rate);
    return mixer->clock;
}

void av_clock_start(AvMixer *mixer)
{
    unsigned key;

    if (mixer->streams == (AUDIO_STREAM | VIDEO_STREAM)) {
        key = ts_interrupts_disable();
        av_clock_set(mixer, -2000 * PTS_PER_MILLISECOND);
        ts_interrupts_restore(key);
        mixer->stopped = 0;
    }
}

void av_stream_get_pts(AvCodec *codec, unsigned position, unsigned short *valid, unsigned long long *pts)
{
    PtsElement *element;

    *valid = 0;
    *pts = 0;
    while (!QUE_empty(codec->queuedPts)) {
        element = (PtsElement *)codec->queuedPts->next;
        if (codec->streamOffset + position <= element->offset)
            break;
        *valid = 1;
        *pts = element->pts;
        QUE_put(codec->freePts, QUE_get(codec->queuedPts));
    }
}

void av_pts_queue_flush(AvCodec *codec)
{
    if (codec->queuedPts) {
        while (!QUE_empty(codec->queuedPts))
            QUE_put(codec->freePts, QUE_get(codec->queuedPts));
        codec->ptsQueued = 0;
    }
}

void av_clock_advance(AvMixer *mixer)
{
    unsigned long long pts;
    float rate = mixer->rate;

    if (mixer->rate == 0.0f)
        rate = mixer->previousRate;
    mixer->samples += (unsigned)(512.0f * rate);
    pts = (unsigned long long)((float)mixer->samples * PTS_PER_SAMPLE);
    pts += mixer->startPts;
    av_clock_set(mixer, pts);
}

int fn_8079fc24(AvMixerInputs *inputs)
{
    AvMixer *mixer;
    unsigned enabled;
    unsigned i;

    av_shared_clock_advance();
    for (i = 0; i < 3; i++) {
        enabled = inputs->enabled[i];
        mixer = inputs->mixers[i];
        if (mixer) {
            if (mixer->streams == AUDIO_STREAM) {
                if (enabled == 0)
                    fn_807a0a2c(mixer, AUDIO);
                else
                    av_clock_advance(mixer);
            } else if (mixer->audioReady == 1) {
                if (enabled == 0) {
                    mixer->audioRunning = 0;
                    fn_807a0a2c(mixer, AUDIO);
                } else {
                    mixer->audioRunning = 1;
                    av_clock_advance(mixer);
                }
            } else {
                mixer->audioRunning = 0;
            }
        }
    }
    return 0;
}

int av_audio_set_start_pts(AvCodec *codec, unsigned position)
{
    AvMixer *mixer = codec->mixer;
    unsigned short valid;
    unsigned long long pts;

    av_stream_get_pts(codec, position, &valid, &pts);
    if (valid) {
        if (mixer->startPtsValid == 0 && pts != 0) {
            mixer->startPtsValid = 1;
            mixer->startPts = pts;
        }
    }
    return 0;
}

int av_audio_get_action(AvMixer *mixer)
{
    int hasVideo;
    long long clock;
    float rate;

    if (mixer)
        hasVideo = mixer->video != 0;
    if (mixer == 0 || hasVideo == 0)
        return 0;

    rate = mixer->rate;
    clock = av_clock_get(mixer);
    if (clock >= 0) {
        if ((rate >= 0.0f && rate <= 1.0f) || rate == 2.0f) {
            if (mixer->audioReady == 1)
                return 0;
            if (mixer->startPtsValid == 1) {
                if (mixer->startPts > clock && mixer->videoReady == 1)
                    return 1;
                fn_807a0868(mixer, AUDIO);
            }
            return 0;
        }
    }
    if (rate >= 0.0f && clock < 0)
        return 1;
    return 2;
}

int av_audio_clock_reset(AvCodec *codec)
{
    AvMixer *mixer = codec->mixer;

    mixer->startPtsValid = 0;
    mixer->startPts = 0;
    mixer->audioRunning = 0;
    mixer->samples = 0;
    mixer->unknown_252 = 0;
    return 0;
}

int av_audio_flush(AvCodec *codec)
{
    AvMixer *mixer = codec->mixer;
    unsigned key;

    key = ts_interrupts_disable();
    av_audio_clock_reset(codec);
    fn_807a0adc(mixer, AUDIO);
    ts_interrupts_restore(key);
    av_pts_queue_flush(codec);
    return 0;
}

int av_video_set_frame_duration(AvCodec *codec, unsigned duration)
{
    AvMixer *mixer = codec->mixer;

    mixer->frameDuration = duration;
    mixer->tolerance = mixer->frameDuration * 5;
    return 0;
}

int av_video_update_pts(AvMixer *mixer, unsigned short *valid, unsigned long long *pts)
{
    unsigned key;

    if (mixer->videoPtsValid == 0) {
        if (*valid) {
            mixer->videoPtsValid = 1;
            mixer->videoPts = *pts;
            if (mixer->audioRunning == 0) {
                key = ts_interrupts_disable();
                av_clock_set(mixer, *pts - mixer->tolerance);
                ts_interrupts_restore(key);
            }
        }
    } else {
        if (*valid) {
            mixer->videoPts = *pts;
        } else if (mixer->rate >= 0.0f && mixer->rate <= 1.0f) {
            mixer->videoPts += mixer->frameDuration;
            *pts = mixer->videoPts;
            *valid = 1;
        }
    }
    return 0;
}

int av_video_get_action(AvMixer *mixer, unsigned short valid, long long pts)
{
    long long clock;
    unsigned tolerance = mixer->tolerance;
    float rate = mixer->rate;

    clock = av_clock_get(mixer);
    if (rate >= 0.0f && clock < 0)
        return 0;
#ifdef IMPROVED
    if (valid == 0) {
        unsigned waiting = video_display_waiting();

        if (waiting < 2) {
            mixer->framesToDrop = 0;
        } else if (waiting > 2 || ++mixer->framesToDrop > STEADY_PICTURES) {
            mixer->framesToDrop = 0;
            mixer->lateFrames++;
            return 2;
        }
        return 1;
    }
#else
    if (valid == 0)
        return 1;
#endif
    if (rate == 0.0f)
        return 1;
    if (rate < 0.0f) {
        if (pts > clock)
            return 1;
        else
            return 3;
    }
    if (pts <= clock - tolerance) {
        if (rate == 1.0f) {
            if (pts <= clock - tolerance * 3 && mixer->framesToDrop == 0)
                mixer->framesToDrop++;
            mixer->lateFrames++;
            return 2;
        }
        return 1;
    }
    if (pts >= clock + tolerance)
        return 3;
    return 1;
}

#ifndef IMPROVED
int av_video_take_drop(AvCodec *codec)
{
    AvMixer *mixer = codec->mixer;
    int drop;
    unsigned key;

    key = ts_interrupts_disable();
    if (mixer->framesToDrop) {
        mixer->framesToDrop--;
        drop = 1;
    } else {
        drop = 0;
    }
    ts_interrupts_restore(key);
    return drop;
}
#endif

int av_video_flush(AvCodec *codec)
{
    AvMixer *mixer = codec->mixer;
    unsigned key;

    fn_807a09a4(mixer, VIDEO);
    key = ts_interrupts_disable();
    mixer->videoPtsValid = 0;
    fn_807a0adc(mixer, VIDEO);
    ts_interrupts_restore(key);
    av_pts_queue_flush(codec);
    if (codec->hasBuffers == 1) {
        while (!QUE_empty(codec->queuedBuffers))
            QUE_put(codec->freeBuffers, QUE_get(codec->queuedBuffers));
        codec->buffersQueued = 0;
    }
    return 0;
}

void fn_807a0868(AvMixer *mixer, unsigned stream)
{
    if (mixer) {
        if (stream == AUDIO)
            ATM_setu(&mixer->audioReady, 1);
        else
            ATM_setu(&mixer->videoReady, 1);
    }
}

void fn_807a08c8(AvCodec *codec, unsigned stream)
{
    AvMixer *mixer = codec->mixer;

    if (stream == VIDEO) {
        ATM_setu(&mixer->videoWaiting, 1);
        ATM_setu(&mixer->unknown_224, 1);
    }
}

void fn_807a0940(AvCodec *codec, unsigned stream)
{
    AvMixer *mixer = codec->mixer;

    if (stream == VIDEO)
        ATM_setu(&mixer->unknown_224, 0);
}

void fn_807a09a4(AvMixer *mixer, unsigned stream)
{
    if (mixer) {
        if (stream == VIDEO) {
            if (mixer->videoReady == 1) {
                ATM_setu(&mixer->videoWaiting, 1);
                if (SEM_pend(mixer->videoSemaphore, 200) == 0)
                    video_display_flush();
            }
        }
    }
}

void fn_807a0a2c(AvMixer *mixer, unsigned stream)
{
    if (mixer) {
        if (stream == VIDEO) {
            if (mixer->videoWaiting == 1) {
                ATM_setu(&mixer->videoWaiting, 0);
                SEM_post(mixer->videoSemaphore);
                if (mixer->unknown_224 == 1)
                    codec_post_command(mixer->video, 39, 0, 0);
            }
        }
    }
}

void fn_807a0adc(AvMixer *mixer, unsigned stream)
{
    if (stream == AUDIO) {
        ATM_setu(&mixer->audioReady, 0);
        ATM_setu(&mixer->audioWaiting, 0);
        ATM_setu(&mixer->unknown_220, 0);
        mixer->audioSemaphore->count = 0;
    } else {
        ATM_setu(&mixer->videoReady, 0);
        ATM_setu(&mixer->videoWaiting, 0);
        ATM_setu(&mixer->unknown_224, 0);
        mixer->videoSemaphore->count = 0;
    }
}
