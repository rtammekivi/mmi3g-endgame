#ifndef HW_SH4_MMI3G_DM642_H
#define HW_SH4_MMI3G_DM642_H

#include "hw/pci/pci_device.h"

#define DM642_MSG_SIZE 0x30
#define DM642_MSG_ID 0
#define DM642_MSG_SEQ 2
#define DM642_MSG_CTX 4
#define DM642_MSG_A 8
#define DM642_MSG_B 0xc
#define DM642_MSG_SINK 0x10

typedef struct DM642Media DM642Media;

typedef struct {
    uint8_t *(*mem)(void *opaque, uint32_t addr, unsigned size);
    void (*reply)(void *opaque, uint8_t *msg);
    void (*post)(void *opaque, const uint8_t *msg);
    void *opaque;
    PCIDevice *pci;
} DM642MediaOps;

typedef enum {
    DM642_NOT_MEDIA,
    DM642_REPLY,
    DM642_DEFER,
} DM642Disposition;

DM642Media *dm642_media_new(const DM642MediaOps *ops);
void dm642_media_reset(DM642Media *m);
DM642Disposition dm642_media_command(DM642Media *m, uint8_t *msg);

typedef void (*DM642PcmSink)(void *opaque, const int16_t *frames,
                             unsigned count, unsigned rate);

void mmi3g_dm642_set_pcm_sink(DM642PcmSink sink, void *opaque);

typedef void (*DM642RouteHook)(void *opaque, const uint32_t (*routes)[3],
                               unsigned n);

void mmi3g_dm642_set_route_hook(DM642RouteHook hook, void *opaque);
#define DSP_IN_ENT3 2
bool mmi3g_dm642_routed(unsigned input);

typedef struct MMI3GMp3 MMI3GMp3;

MMI3GMp3 *mmi3g_mp3_new(void);
void mmi3g_mp3_reset(MMI3GMp3 *d);
uint64_t mmi3g_mp3_feed(MMI3GMp3 *d, const uint8_t *p, unsigned n,
                        DM642PcmSink sink, void *opaque);
uint64_t mmi3g_mp3_flush(MMI3GMp3 *d, DM642PcmSink sink, void *opaque);

#endif
