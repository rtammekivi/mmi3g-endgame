#ifndef HBFAB_H
#define HBFAB_H

#include <stdint.h>
#include <pthread.h>
#include "pcidma.h"

struct hbfab_channel;
#define HW_CONTEXT_T struct hbfab_card
#define MIXER_CONTEXT_T struct hbfab_card
#define PCM_SUBCHN_CONTEXT_T ado_pcm_subchn_t
#include <audio_driver.h>
#include <sys/trace.h>

#define HBFAB_MAX_CHANNELS 10
#define HBFAB_DEVICE_NAME_LEN 17

#define HBFAB_MODE_NONE 0
#define HBFAB_MODE_DMA 1
#define HBFAB_MODE_COPY 2
#define HBFAB_MODE_BOUNCE 3

#define HBFAB_TRACE _NTO_TRACE_INSERTUSRSTREVENT

#define HBFAB_DEBUG(lvl, args...) \
    { \
        if (global_options.db_lvl & (lvl)) \
            ado_error(args); \
    }

typedef struct {
    volatile uint8_t ctrl;
    volatile uint8_t _pad01[3];
    volatile uint8_t status;
    volatile uint8_t _pad05[3];
    volatile uint8_t features;
    volatile uint8_t _pad09[3];
    volatile uint8_t pagesize;
    volatile uint8_t _pad0d[3];
    volatile uint8_t intclear;
    volatile uint8_t _pad11[7];
    volatile uint8_t intmask;
    volatile uint8_t _pad19[3];
    volatile uint8_t intctrl;
    volatile uint8_t _pad1d[3];
    volatile uint8_t modrev;
    volatile uint8_t _pad21[3];
    volatile uint16_t level;
} hbfab_regs_t;

typedef struct hbfab_channel {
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
    hbfab_regs_t *regs;
    uint32_t dmaAddr;
    uint32_t fpgaPageSize;
    uint32_t _pad70;
    uint32_t features;
    uint8_t voices;
    uint8_t _pad79[3];
    int rate;
    uint8_t ctrlval;
    uint8_t _pad81[3];
    uint8_t *bounceVirt;
    uint32_t bouncePhys;
    uint32_t bounceSize;
    int bounceFrag;
    uint32_t bounceCount;
    uint32_t bounceIdx;
    int bounceAlign;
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
    uint8_t _padc6[26];
    int debugPos;
    void *debugVirt;
    int debugSize;
    int debugFd;
    uint8_t flush;
    volatile uint8_t mode;
    uint8_t _padf2[2];
    int dma;
    int irq;
    pcidma_chan_t *dmaHandle;
} hbfab_t;

struct hbfab_card {
    uint32_t _pad00;
    ado_mixer_t *mixer;
    ado_mixer_delement_t *vol;
    ado_mixer_delement_t *mute;
    ado_mixer_dgroup_t *group;
};

extern hbfab_t *hbfabChannel[HBFAB_MAX_CHANNELS];
extern uint32_t optBaseAddr[HBFAB_MAX_CHANNELS];
extern char optDeviceName[HBFAB_MAX_CHANNELS][HBFAB_DEVICE_NAME_LEN];
extern uint8_t optMode[HBFAB_MAX_CHANNELS];
extern uint8_t optNoninterleave[HBFAB_MAX_CHANNELS];
extern int optDebug[HBFAB_MAX_CHANNELS];
extern volatile char optWatchdog;
extern int availChannelCount;
extern unsigned int vendorId;
extern unsigned int deviceId;
extern ado_mutex_t intLock;

void hbfab_TxEnable(hbfab_t *ch);
void hbfab_TxDisable(hbfab_t *ch);
void writeData(hbfab_t *ch, char page);
int reloadDMAEngine(hbfab_t *ch, char page);
uint32_t memPhys(void *addr);
uint64_t time_stamp_us(void);
int hbfab_init_channel(hbfab_t *ch, char *name);
int hwAttach(unsigned int vendor, unsigned int device);
void *mapDeviceWindow(int offset, uint32_t size);
void hbfab_reset(hbfab_t *ch);
void hbfab_interrupt(HW_CONTEXT_T *hw, int32_t irq);
void *hbfab_watchdog(void *arg);
int32_t hbfab_mixer_reset(MIXER_CONTEXT_T *hw);
unsigned char fpga_get_modulrev(hbfab_regs_t *regs, unsigned char idx);
void fpga_show_modulversion(hbfab_regs_t *regs);
void signalHandler(int sig);
void endProcess(int status);
int ado_pcm_symname(ado_pcm_t *pcm, int type, char *name);

#endif
