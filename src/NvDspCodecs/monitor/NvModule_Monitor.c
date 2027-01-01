#line 1 "NvModule_Monitor.c"
#include <assert.h>
#include "transfer/NvTransferScheduler.h"
#include "monitor.h"

#define FOREVER ((unsigned)-1)
#define CODEC_TYPE_MASK 0x3f00
#define MESSAGE_ERROR 0x40
#define MESSAGE_REPLY 0x80
#define HOST_HEAP_SIZE 3584
#define CACHE_LINE 128
#define IALG_EXTERNAL 17
#define IALG_WRITEONCE 2

typedef MesgHandler *CodecHandler;
typedef MesgHandler *MixerHandler;

typedef struct {
    unsigned short type;
    unsigned short sequence;
    unsigned channel;
    unsigned unknown_8;
    unsigned unknown_12;
    unsigned unknown_16;
    unsigned unknown_20;
    unsigned cookie;
    unsigned unknown_28;
    unsigned unknown_32;
    unsigned unknown_36;
    unsigned unknown_40[2];
} SchedulerRequest;

typedef struct {
    unsigned short type;
    unsigned short sequence;
    unsigned cookie;
    volatile U32 *write;
    volatile U32 *read;
    unsigned unknown_16[8];
} SchedulerReply;

enum {
    CODEC_PCMDEC = 0x100,
    CODEC_AC3DEC = 0x200,
    CODEC_MP3DEC = 0x400,
    CODEC_MP4VDEC = 0x500,
    CODEC_MPEG2DEC = 0x600,
    CODEC_AUDIO_MIXER = 0x800,
    CODEC_WMADEC = 0x900,
    CODEC_MP3ENC = 0xa00,
    CODEC_AV_MIXER = 0xb00,
    CODEC_TESTDEC = 0xc00,
    CODEC_TESTENC = 0xd00,
    CODEC_DIVXVDEC = 0xe00,
    CODEC_WMVDEC = 0xf00,
    CODEC_H264BPDEC = 0x1000,
    CODEC_H264MPDEC = 0x1100,
    CODEC_DTSADEC = 0x1200,
    CODEC_AACLCDEC = 0x1300,
    CODEC_DTCP = 0x1400,
    CODEC_SBCENC = 0x1500,
    CODEC_SBCDEC = 0x1600,
    CODEC_HEARTBEAT = 0x1700
};

enum {
    MESSAGE_OPEN = 0,
    MESSAGE_CLOSE = 1,
    MESSAGE_OPEN_INPUT = 27,
    MESSAGE_OPEN_OUTPUT = 28,
    MESSAGE_CLOSE_CHANNEL = 30,
    MESSAGE_GET_VERSION = 38,
    MESSAGE_HEARTBEAT_RESET = 253
};

extern NVTIMon *pNVTIMon;
extern int heap_system;
extern int heap_internal;
extern int heap_shared;
extern int heap_bitstream;
#ifdef IMPROVED
extern int heap_audio;
#endif
extern HostQueue var_80819870[4];
extern NVTS var_80817788;
extern NVTS_CHANNEL *var_8081c9b8[];

extern Ptr MEM_alloc(int segment, unsigned size, unsigned align);
extern Ptr MEM_valloc(int segment, unsigned size, unsigned align, char value);
extern int MEM_free(int segment, Ptr address, unsigned size);
extern void fn_8097a6c0(Ptr semaphore);
extern void *memset(void *to, int value, unsigned size);
extern void nv_cache_wbinv(void *address, unsigned size);
extern int host_queue_read(HostQueue *queue, HostMessage *message);
extern int host_queue_write(HostQueue *queue, HostMessage *message);
extern void heartbeat_reset(void);

extern int audio_mixer_init(void);
extern int dtcp_init(void);
extern int heartbeat_init(void);
extern int av_mixer_init(MixerHandler *mixer);
extern int pcmdec_init(CodecHandler *codec);
extern int mp3dec_init(CodecHandler *codec);
extern int ac3dec_init(CodecHandler *codec);
extern int wmadec_init(CodecHandler *codec);
extern int mpeg2dec_init(CodecHandler *codec);
extern int mp4vdec_init(CodecHandler *codec);
extern int mp3enc_init(CodecHandler *codec);
extern int divxvdec_init(CodecHandler *codec);
extern int wmvdec_init(CodecHandler *codec);
extern int h264bpdec_init(CodecHandler *codec);
extern int h264mpdec_init(CodecHandler *codec);
extern int aaclcdec_init(CodecHandler *codec);
extern int sbcenc_init(CodecHandler *codec);
extern int dtsadec_init(CodecHandler *codec);
extern int sbcdec_init(CodecHandler *codec);
extern int testdec_init(CodecHandler *codec);
extern int testenc_init(CodecHandler *codec);

extern int audio_mixer_exit(void);
extern int dtcp_exit(void);
extern int heartbeat_exit(void);
extern int av_mixer_exit(MixerHandler mixer);
extern int pcmdec_exit(CodecHandler codec);
extern int mp3dec_exit(CodecHandler codec);
extern int ac3dec_exit(CodecHandler codec);
extern int wmadec_exit(CodecHandler codec);
extern int mpeg2dec_exit(CodecHandler codec);
extern int mp4vdec_exit(CodecHandler codec);
extern int mp3enc_exit(CodecHandler codec);
extern int divxvdec_exit(CodecHandler codec);
extern int wmvdec_exit(CodecHandler codec);
extern int h264bpdec_exit(CodecHandler codec);
extern int h264mpdec_exit(CodecHandler codec);
extern int aaclcdec_exit(CodecHandler codec);
extern int sbcenc_exit(CodecHandler codec);
extern int dtsadec_exit(CodecHandler codec);
extern int sbcdec_exit(CodecHandler codec);
extern int testdec_exit(CodecHandler codec);
extern int testenc_exit(CodecHandler codec);

#line 150
void monitor_host_interrupt(HostQueue *arg)
{
    HostQueue *queue = arg;

    fn_8097a6c0(queue->semaphore);
}

int monitor_alloc(NVTIMon **monitor)
{
    int status = 0;

    *monitor = nv_mem_calloc(heap_system, HOST_HEAP_SIZE, 4);
    return status;
}

int monitor_free(NVTIMon *monitor)
{
    unsigned status = 0;

    status = nv_mem_free(heap_system, monitor, HOST_HEAP_SIZE);
    if (status != 1)
        return 1;
    return status;
}

void monitor_task(void)
{
    int result = 0;
    MesgHandler *mesgHandler = 0;
    unsigned short index;
    int running = 0;
    int status = 0;
    HostMessage reply;
    HostMessage message;
    SchedulerReply schedulerReply;
    SchedulerRequest *request;
    unsigned inputCreated = 0;
    unsigned outputCreated = 0;
    unsigned half, limit, unknown_36, unknown_32, unknown_28;
    NVTS_CHANNEL *channel;

    result = monitor_alloc(&pNVTIMon);
    running = 1;
    while (running) {
        if (host_queue_read(&var_80819870[0], &message)) {
            SEM_pend(var_80819870[0].semaphore, FOREVER);
            continue;
        }
        reply.cookie = message.cookie;
        reply.sequence = message.sequence;
        reply.handle = message.handle;
        status = 0;
        switch (message.type & 0xff) {
        case MESSAGE_OPEN:
            if (codec_slot_find_free(pNVTIMon, &index) == 0) {
                if (codec_init_by_type(&pNVTIMon->pRegMesgHandlers[index], message.type & CODEC_TYPE_MASK)) {
                    status = MESSAGE_ERROR | MESSAGE_OPEN;
                    break;
                }
                mesgHandler = pNVTIMon->pRegMesgHandlers[index];
                mesgHandler->RegIndex = index;
                mesgHandler->hostQueue = &var_80819870[1];
                codec_slot_register(pNVTIMon, mesgHandler, 0);
                result = mesgHandler->handleMessage(mesgHandler, &message);
                if (result)
                    status = MESSAGE_ERROR | MESSAGE_OPEN;
            } else {
                status = MESSAGE_ERROR | MESSAGE_OPEN;
            }
            break;
        case MESSAGE_GET_VERSION:
            reply.type = MESSAGE_REPLY | MESSAGE_GET_VERSION;
            reply.value = 1005;
            host_queue_write(&var_80819870[1], &reply);
            break;
        case 2: case 3: case 4: case 5: case 7: case 8: case 9: case 11: case 14: case 15:
        case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
        case 29: case 33: case 34: case 35:
            index = message.handle;
            if (codec_slot_lookup(pNVTIMon, index, &mesgHandler)) {
                status = 13;
                break;
            }
            result = mesgHandler->handleMessage(mesgHandler, &message);
            if (result)
                status = (message.type & 0xff) | MESSAGE_ERROR;
            break;
        case MESSAGE_CLOSE:
            index = message.handle;
            if (codec_slot_lookup(pNVTIMon, index, &mesgHandler)) {
                status = 13;
                break;
            }
            result = mesgHandler->handleMessage(mesgHandler, &message);
            if (result) {
                status = MESSAGE_ERROR | MESSAGE_CLOSE;
                break;
            }
            codec_slot_unregister(pNVTIMon, mesgHandler);
            if (codec_exit_by_type(mesgHandler, message.type & CODEC_TYPE_MASK)) {
                status = MESSAGE_ERROR | MESSAGE_CLOSE;
                break;
            }
            reply.type = (message.type & CODEC_TYPE_MASK) | MESSAGE_REPLY | MESSAGE_CLOSE;
            host_queue_write(&var_80819870[1], &reply);
            break;
        case MESSAGE_OPEN_INPUT:
            request = (SchedulerRequest *)&message;
            if (half == 0) {
            }
            half = request->unknown_16 / 2;
            limit = request->unknown_16 - 1024;
            unknown_36 = request->unknown_36;
            unknown_32 = request->unknown_32;
            unknown_28 = request->unknown_28;
            if (0 == transfer_scheduler_channel_create(&var_80817788, 0, unknown_28, request->unknown_16, request->unknown_20,
                                                  request->unknown_12, &schedulerReply.read,
                                                  &schedulerReply.write, 0, (void *)1, half, limit, unknown_36, unknown_32,
                                                  &var_8081c9b8[request->channel & 0x7fffffff],
                                                  request->channel & 0x7fffffff, request->cookie)) {
                schedulerReply.type = (request->type & CODEC_TYPE_MASK) | MESSAGE_REPLY | MESSAGE_OPEN_INPUT;
                schedulerReply.sequence = request->sequence;
                schedulerReply.cookie = request->cookie;
                host_queue_write(&var_80819870[3], (HostMessage *)&schedulerReply);
                if (0 == inputCreated && 0 == outputCreated)
                    transfer_scheduler_kick(&var_80817788);
                inputCreated = 1;
            }
            break;
        case MESSAGE_OPEN_OUTPUT:
            request = (SchedulerRequest *)&message;
            half = request->unknown_20 / 2;
            limit = request->unknown_20 - 1024;
            unknown_36 = request->unknown_36;
            unknown_32 = request->unknown_32;
            unknown_28 = request->unknown_28;
            if (0 == transfer_scheduler_channel_create(&var_80817788, 1, unknown_28, request->unknown_16, request->unknown_20,
                                                  request->unknown_12, &schedulerReply.read,
                                                  &schedulerReply.write, 0, (void *)1, half, limit, unknown_36, unknown_32,
                                                  &var_8081c9b8[request->channel & 0x7fffffff],
                                                  request->channel & 0x7fffffff, request->cookie)) {
                schedulerReply.type = (request->type & CODEC_TYPE_MASK) | MESSAGE_REPLY | MESSAGE_OPEN_INPUT;
                schedulerReply.sequence = request->sequence;
                schedulerReply.cookie = request->cookie;
                host_queue_write(&var_80819870[3], (HostMessage *)&schedulerReply);
                if (0 == inputCreated && 0 == outputCreated)
                    transfer_scheduler_kick(&var_80817788);
                outputCreated = 1;
            }
            break;
        case MESSAGE_CLOSE_CHANNEL:
            request = (SchedulerRequest *)&message;
            channel = transfer_scheduler_channel_find(&var_80817788, request->channel & 0x7fffffff);
            if (channel) {
                if (0 == transfer_scheduler_channel_delete(channel)) {
                    schedulerReply.type = (request->type & CODEC_TYPE_MASK) | MESSAGE_REPLY | MESSAGE_CLOSE_CHANNEL;
                    schedulerReply.sequence = request->sequence;
                    schedulerReply.cookie = request->cookie;
                    host_queue_write(&var_80819870[3], (HostMessage *)&schedulerReply);
                    break;
                }
                if (status == 13) {
                }
            }
            status = MESSAGE_ERROR | MESSAGE_CLOSE_CHANNEL;
            break;
        case MESSAGE_HEARTBEAT_RESET:
            heartbeat_reset();
            break;
        default:
            status = 76;
        }
        if (status & MESSAGE_ERROR) {
            reply.type = (message.type & CODEC_TYPE_MASK) | status;
            host_queue_write(&var_80819870[1], &reply);
        }
    }
    monitor_free(pNVTIMon);
}

void fn_807a68d8(void)
{
}

#line 408
Ptr nv_mem_alloc(unsigned segment, unsigned size, unsigned align)
{
    Ptr ptr;

    if (segment == heap_shared || segment == heap_bitstream) {
        align = CACHE_LINE;
        if (size & (CACHE_LINE - 1)) {
            size &= ~(CACHE_LINE - 1);
            size += CACHE_LINE;
        }
    }

    ptr = MEM_alloc(segment, size, align);

#line 423
    assert(ptr != ((Ptr)0));
    return ptr;
}

#line 430
Ptr nv_mem_calloc(unsigned segment, unsigned size, unsigned align)
{
    Ptr ptr;

    if (segment == heap_shared || segment == heap_bitstream) {
        align = CACHE_LINE;
        if (size & (CACHE_LINE - 1)) {
            size &= ~(CACHE_LINE - 1);
            size += CACHE_LINE;
        }
    }

    ptr = MEM_valloc(segment, size, align, 0);

#line 446
    assert(ptr != ((Ptr)0));

    if (segment == heap_shared || segment == heap_bitstream)
        nv_cache_wbinv(ptr, size);
    return ptr;
}

#line 457
Bool nv_mem_free(unsigned segment, Ptr address, unsigned size)
{
    int status;

    if (segment == heap_shared || segment == heap_bitstream) {
        if (size & (CACHE_LINE - 1)) {
            size &= ~(CACHE_LINE - 1);
            size += CACHE_LINE;
        }
    }

    status = MEM_free(segment, address, size);

#line 473
    assert(status == ((Bool)1));
    return status;
}

void nv_memset(void *to, int value, unsigned size)
{
    memset(to, value, size);
}

#ifdef IMPROVED
int memtab_alloc(IALG_MemRec *memTab, unsigned short count, unsigned segment)
{
    IALG_MemRec *record = memTab;
    IALG_MemRec *end = memTab + count;
    unsigned heap;

    for (; record < end; record++) {
        if (!record->size || (record->attrs == IALG_WRITEONCE && record->base))
            continue;
        heap = record->space != IALG_EXTERNAL && segment != heap_audio ? heap_internal : segment;
        record->base = nv_mem_calloc(heap, record->size, record->alignment);
    }
    return count == 0;
}

int memtab_free(IALG_MemRec *memTab, unsigned short count, unsigned segment)
{
    IALG_MemRec *record = memTab;
    IALG_MemRec *end = memTab + count;
    unsigned heap;

    for (; record < end; record++) {
        if (!record->size || record->attrs == IALG_WRITEONCE)
            continue;
        heap = record->space != IALG_EXTERNAL && segment != heap_audio ? heap_internal : segment;
        nv_mem_free(heap, record->base, record->size);
    }
    return count == 0;
}
#else
int memtab_alloc(IALG_MemRec *memTab, unsigned short count, unsigned segment)
{
    unsigned short i = 0;
    unsigned short failed = 0;
    IALG_MemRec *record = memTab;
    unsigned heap;

    if (count == 0)
        return 1;

    for (i = 0; i < count; i++) {
        if (record[i].attrs == IALG_WRITEONCE && record[i].base)
            continue;
        if (record[i].size) {
            if (record[i].space != IALG_EXTERNAL)
                heap = heap_internal;
            else
                heap = segment;
            record[i].base = nv_mem_calloc(heap, record[i].size, record[i].alignment);
            if (record[i].base == 0) {
                failed = 1;
                break;
            }
        }
    }

    if (failed == 1) {
        for (i--; i == 0; i--) {
            if (record[i].attrs != IALG_WRITEONCE) {
                if (record[i].space != IALG_EXTERNAL)
                    heap = heap_internal;
                else
                    heap = segment;
                nv_mem_free(heap, record[i].base, record[i].size);
            }
        }
        return 1;
    }
    return 0;
}

int memtab_free(IALG_MemRec *memTab, unsigned short count, unsigned segment)
{
    unsigned short i;
    unsigned heap;
    IALG_MemRec *record = memTab;

    if (count == 0)
        return 1;

    for (i = 0; i < count; i++) {
        if (record[i].attrs != IALG_WRITEONCE) {
            if (record[i].space != IALG_EXTERNAL) {
                heap = heap_internal;
            } else {
                heap = segment;
            }
            if (record[i].size)
                nv_mem_free(heap, record[i].base, record[i].size);
        }
    }
    return 0;
}
#endif

#line 580
int codec_slot_find_free(NVTIMon *pNVTIMon, unsigned short *index)
{
    unsigned i = 1;

    while (pNVTIMon->pRegMesgHandlers[i] && i < 16)
        i++;

#line 589
    assert(i < 16);
    if (i >= 16)
        return 1;
    *index = i;
    return 0;
}

#line 602
void codec_slot_register(NVTIMon *pNVTIMon, MesgHandler *mesgHandler, int unused)
{

    assert(mesgHandler->RegIndex < 16);
    pNVTIMon->pRegMesgHandlers[mesgHandler->RegIndex] = mesgHandler;
}

#line 611
void codec_slot_unregister(NVTIMon *pNVTIMon, MesgHandler *mesgHandler)
{

    assert(mesgHandler->RegIndex < 16);
    assert(pNVTIMon->pRegMesgHandlers[mesgHandler->RegIndex] == mesgHandler);
    pNVTIMon->pRegMesgHandlers[mesgHandler->RegIndex] = 0;
}

int codec_slot_lookup(NVTIMon *pNVTIMon, unsigned index, MesgHandler **mesgHandler)
{
    if (index < 16) {
        if (pNVTIMon->pRegMesgHandlers[index]) {
            *mesgHandler = pNVTIMon->pRegMesgHandlers[index];
            return 0;
        }
    }
    return 1;
}

int codec_init_by_type(MesgHandler **mesgHandler, int type)
{
    CodecHandler *codec = mesgHandler;
    MixerHandler *mixer = mesgHandler;

    switch (type) {
    case CODEC_AUDIO_MIXER:
        return audio_mixer_init();
    case CODEC_DTCP:
        return dtcp_init();
    case CODEC_HEARTBEAT:
        return heartbeat_init();
    case CODEC_AV_MIXER:
        return av_mixer_init(mixer);
    case CODEC_PCMDEC:
        return pcmdec_init(codec);
    case CODEC_MP3DEC:
        return mp3dec_init(codec);
    case CODEC_AC3DEC:
        return ac3dec_init(codec);
    case CODEC_WMADEC:
        return wmadec_init(codec);
    case CODEC_MPEG2DEC:
        return mpeg2dec_init(codec);
    case CODEC_MP4VDEC:
        return mp4vdec_init(codec);
    case CODEC_MP3ENC:
        return mp3enc_init(codec);
    case CODEC_DIVXVDEC:
        return divxvdec_init(codec);
    case CODEC_WMVDEC:
        return wmvdec_init(codec);
    case CODEC_H264BPDEC:
        return h264bpdec_init(codec);
    case CODEC_H264MPDEC:
        return h264mpdec_init(codec);
    case CODEC_AACLCDEC:
        return aaclcdec_init(codec);
    case CODEC_SBCENC:
        return sbcenc_init(codec);
    case CODEC_DTSADEC:
        return dtsadec_init(codec);
    case CODEC_SBCDEC:
        return sbcdec_init(codec);
    case CODEC_TESTDEC:
        return testdec_init(codec);
    case CODEC_TESTENC:
        return testenc_init(codec);
    default:
        return 1;
    }
}

int codec_exit_by_type(MesgHandler *mesgHandler, int type)
{
    CodecHandler codec = mesgHandler;
    MixerHandler mixer = mesgHandler;

    switch (type) {
    case CODEC_AUDIO_MIXER:
        return audio_mixer_exit();
    case CODEC_DTCP:
        return dtcp_exit();
    case CODEC_HEARTBEAT:
        return heartbeat_exit();
    case CODEC_AV_MIXER:
        return av_mixer_exit(mixer);
    case CODEC_PCMDEC:
        return pcmdec_exit(codec);
    case CODEC_MP3DEC:
        return mp3dec_exit(codec);
    case CODEC_AC3DEC:
        return ac3dec_exit(codec);
    case CODEC_WMADEC:
        return wmadec_exit(codec);
    case CODEC_MPEG2DEC:
        return mpeg2dec_exit(codec);
    case CODEC_MP4VDEC:
        return mp4vdec_exit(codec);
    case CODEC_MP3ENC:
        return mp3enc_exit(codec);
    case CODEC_DIVXVDEC:
        return divxvdec_exit(codec);
    case CODEC_WMVDEC:
        return wmvdec_exit(codec);
    case CODEC_H264BPDEC:
        return h264bpdec_exit(codec);
    case CODEC_H264MPDEC:
        return h264mpdec_exit(codec);
    case CODEC_AACLCDEC:
        return aaclcdec_exit(codec);
    case CODEC_SBCENC:
        return sbcenc_exit(codec);
    case CODEC_DTSADEC:
        return dtsadec_exit(codec);
    case CODEC_SBCDEC:
        return sbcdec_exit(codec);
    case CODEC_TESTDEC:
        return testdec_exit(codec);
    case CODEC_TESTENC:
        return testenc_exit(codec);
    default:
        return 1;
    }
}
