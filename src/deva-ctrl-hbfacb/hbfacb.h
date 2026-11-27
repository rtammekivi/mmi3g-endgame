#ifndef HBFACB_H
#define HBFACB_H

#include <stdint.h>
#include <pthread.h>
#include "pcidma.h"

struct hbfacb_channel;
#define HW_CONTEXT_T struct hbfacb_card
#define MIXER_CONTEXT_T struct hbfacb_card
#define PCM_SUBCHN_CONTEXT_T ado_pcm_subchn_t
#include <audio_driver.h>
#include <sys/trace.h>

#define HBFACB_MAX_CHANNELS 5
#define HBFACB_DEVICE_NAME_LEN 17

#define HBFACB_MODE_NONE 0
#define HBFACB_MODE_DMA 1
#define HBFACB_MODE_COPY 2
#define HBFACB_MODE_BOUNCE 3

#define HBFACB_TRACE _NTO_TRACE_INSERTUSRSTREVENT

#define HBFACB_DEBUG(lvl, args...) \
    { \
        if (global_options.db_lvl & (lvl)) \
            ado_error(args); \
    }

typedef struct {
    volatile uint16_t ctrl;
    volatile uint16_t _pad02;
    volatile uint8_t status;
    volatile uint8_t _pad05[3];
    volatile uint16_t features;
    volatile uint16_t _pad0a[3];
    volatile uint16_t intmask;
    volatile uint16_t _pad12;
    volatile uint16_t intstatus;
    volatile uint16_t _pad16[5];
    volatile uint8_t modrev;
    volatile uint8_t _pad21[15];
    volatile uint16_t level;
} hbfacb_regs_t;

typedef struct hbfacb_channel {
    ado_pcm_t *pcm;
    uint32_t _pad04;
    ado_pcm_subchn_t *subchn;
    uint32_t _pad0c[3];
    uint8_t present;
    uint8_t _pad19[3];
    ado_pcm_cap_t cap;
    ado_mutex_t hw_lock;
    uint32_t totalBytes;
    uint32_t position;
    uint64_t timestamp;
    void *base;
    hbfacb_regs_t *regs;
    uint32_t dmaAddr;
    uint32_t fpgaPageSize;
    uint8_t _pad70;
    uint8_t _pad71[3];
    uint32_t features;
    uint8_t voices;
    uint8_t stereo;
    uint8_t _pad7a[2];
    int rate;
    uint8_t overrun;
    uint8_t _pad81[3];
    uint8_t *bounceVirt;
    uint32_t bouncePhys;
    uint32_t bounceSize;
    int bounceFrag;
    uint32_t bounceCount;
    uint32_t bounceIdx;
    int bounceAlign;
    uint8_t bounceFill;
    uint8_t _pada1[3];
    uint8_t *hostVirt;
    uint32_t hostPhys;
    uint32_t hostBufSize;
    uint32_t hostPageSize;
    uint32_t curPage;
    uint32_t hostPageCount;
    uint32_t hostFragSize;
    uint32_t hostFragCount;
    uint32_t curFrag;
    uint8_t reqVoices;
    uint8_t noninterleave;
    uint8_t _padca[24];
    uint8_t mode;
    uint8_t dropmode;
    int dma;
    int irq;
    pcidma_chan_t *dmaHandle;
} hbfacb_t;

struct hbfacb_card {
    uint32_t _pad00;
    ado_mutex_t lock;
    ado_mixer_t *mixer;
    ado_mixer_delement_t *vol;
    ado_mixer_delement_t *mute;
    ado_mixer_dgroup_t *group;
};

extern hbfacb_t *hbfacbChannel[HBFACB_MAX_CHANNELS];
extern uint32_t optBaseAddr[HBFACB_MAX_CHANNELS];
extern char optDeviceName[HBFACB_MAX_CHANNELS][HBFACB_DEVICE_NAME_LEN];
extern uint8_t optMode[HBFACB_MAX_CHANNELS];
extern uint8_t optNoninterleave[HBFACB_MAX_CHANNELS];
extern int optDebug[HBFACB_MAX_CHANNELS];
extern volatile char optWatchdog;
extern int availChannelCount;
extern unsigned int vendorId;
extern unsigned int deviceId;
extern int cardBaseAddr;
extern ado_mutex_t intLock;

void hbfacb_RxEnable(hbfacb_t *ch);
void hbfacb_RxDisable(hbfacb_t *ch);
void readData(hbfacb_t *ch);
int reloadDMAEngine(hbfacb_t *ch);
uint32_t memPhys(void *addr);
uint64_t time_stamp_us(void);
int hbfacb_init_channel(hbfacb_t *ch);
int hwAttach(unsigned int vendor, unsigned int device);
void *mapDeviceWindow(int offset, uint32_t size);
int hbfacb_reset(hbfacb_t *ch);
void hbfacb_interrupt(HW_CONTEXT_T *hw, int32_t irq);
void *hbfacb_watchdog(void *arg);
int32_t hbfacb_mixer_reset(MIXER_CONTEXT_T *hw);
unsigned char fpga_get_modulrev(hbfacb_regs_t *regs, unsigned char idx);
int fpga_show_modulversion(hbfacb_regs_t *regs);
void signalHandler(int sig);
void endProcess(int status);
int ado_pcm_symname(ado_pcm_t *pcm, int type, char *name);

#endif
