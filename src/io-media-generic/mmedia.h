#ifndef MMEDIA_H
#define MMEDIA_H

#include <stdint.h>
#include <aoi/aoi.h>

#define MM_STATUS_STOPPED 0x0004
#define MM_STATUS_PAUSED 0x0020
#define MM_STATUS_PLAYING 0x0080

#define MM_EVENT_TRACK 4

#define MEDIA_TYPE_AUDIO 0x00000004
#define MEDIA_TYPE_COMPRESSED 0x80000000

typedef struct MmGraph MmGraph_t;
typedef struct MmFilter MmFilter_t;
typedef struct MmChannel MmChannel_t;

struct media_control {
    int32_t (*start)(MmFilter_t *f, int64_t mt);
    int32_t (*stop)(MmFilter_t *f);
    int32_t (*pause)(MmFilter_t *f);
    int32_t (*resume)(MmFilter_t *f);
    int32_t (*status)(MmFilter_t *f);
};

MmGraph_t *MmCreateGraph(const char *type) __asm__("FUN_08062520");
int32_t MmDestroyGraph(MmGraph_t *g) __asm__("FUN_080625e0");
int32_t MmDestroyFilter(MmFilter_t *f) __asm__("FUN_080627e0");
int32_t MmFinalizeGraph(MmGraph_t *g) __asm__("FUN_08062f20");
int32_t MmAttachChannels(MmChannel_t *out, MmChannel_t *in) __asm__("FUN_08063380");
int32_t MmStop(void *mm) __asm__("FUN_08063820");
int32_t MmStart(void *mm, int64_t mt) __asm__("FUN_08063960");
int32_t MmPause(void *mm) __asm__("FUN_08063b80");
int32_t MmResume(void *mm) __asm__("FUN_08063ca0");
int32_t MmScanForward(void *mm, int32_t speed, int32_t skip) __asm__("FUN_08064280");
int32_t MmScanBackward(void *mm, int32_t speed, int32_t skip) __asm__("FUN_08064400");
uint32_t MmStatus(void *mm) __asm__("FUN_08064580");
void *MmGetResourceValue(void *mm, const char *name) __asm__("FUN_08064880");
int32_t MmSetResourceValue(void *mm, const char *name, const void *value) __asm__("FUN_080648c0");
MmFilter_t *MmFindFilter(MmGraph_t *g, const char *name) __asm__("FUN_080651c0");
MmFilter_t *MmFindMediaReader(MmGraph_t *g, AOIStream_t *s) __asm__("FUN_080653c0");
MmChannel_t *MmAcquireOutputChannel(MmFilter_t *f, uint32_t type) __asm__("FUN_08065580");
MmChannel_t *MmAcquireInputChannel(MmFilter_t *f, uint32_t type) __asm__("FUN_08065640");
int32_t MmEventSubscribe(void *mm, int32_t event, void (*fn)(void *mm, int32_t event, void *data, uint32_t size, void *arg),
                         void *arg) __asm__("FUN_08061f60");
int32_t MmSetOutputStream(MmFilter_t *f, AOIStream_t *s) __asm__("FUN_08065700");

#endif
