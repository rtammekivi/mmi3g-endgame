#include "hbfab.h"
#include "hbslog.h"
#include "fpga.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syspage.h>
#include <sys/slog.h>
#include <unistd.h>

#ifdef __USAGE
%C - Audio driver for Becker FPGA Audio Port

This is a DLL of the io-audio system.

Options:

    vid=xxxx        PCI verndor ID
    
    did=xxxx        PCI device ID
    
    device=xxx      start of device options for device named xxx
    
    *** The following option must FOLLOW a device option
    
    int=xxx         Interrupt (default = none) (must be specified for each module)

    dma=xxx         SH4 PCIDMA Channel (default = disable)
    
    base=xxx        Base address of the FPGA module (must be specified for each module)
    
    mode=xxxxx      Transfer mode to use (dma, copy, bounce) (default = copy)
    
    drain           If the stream is stopped for whatevery reason, wait for FPGA buffer to 
                    become empty instead of possibly deleting data from the FPGA buffer.
    
    pages=xxxx      Number of buffer pages in the driver (io-audio) (default=2)
    
    pagesize=xxxxx  The size of the buffer pages in bytes (default = 8192)
                    Please use only values that are at least a multiple of 32
                    (cache line alignment). Better use multiples of 4KB, since
                    the MMU will have to allocate memory pages at this size anyway.
                   
                    The total buffer size in the driver is pages*pagesize.
    
Example:

io-audio -v -dhbfab vid=0x10ee,did=0x7050,device=MicOUT,base=0x0140000,int=3,mode=dma,dma=1          
#endif

void *ado_pcm_buf_map(ado_pcm_config_t *config, off64_t phys, size_t size, uint32_t flags);
void ado_pcm_buf_free(ado_pcm_config_t *config);

volatile char optWatchdog = 0;
int availChannelCount = 0;
unsigned int vendorId = 0x10ee;
unsigned int deviceId = 0x7007;
unsigned char slogSeverity = _SLOG_INFO;

hbfab_t *hbfabChannel[HBFAB_MAX_CHANNELS];
uint32_t optBaseAddr[HBFAB_MAX_CHANNELS];
char optDeviceName[HBFAB_MAX_CHANNELS][HBFAB_DEVICE_NAME_LEN];
uint8_t optMode[HBFAB_MAX_CHANNELS];
uint8_t optNoninterleave[HBFAB_MAX_CHANNELS];
int optDebug[HBFAB_MAX_CHANNELS];
ado_mutex_t intLock;

static char *get_QNX_info(char *key);

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

char *TRANSFER_MODES[] = { "none", "dma", "copy", "bounce" };

void hbfab_TxEnable(hbfab_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfab_TxEnable: hbfab_channel was NULL");
        return;
    }
    TraceEvent(HBFAB_TRACE, 0, "AUDIO - hbfab_TxEnable");
    ch->curPage = 0;
    ch->curFrag = 0;
    switch (ch->mode) {
    case HBFAB_MODE_COPY:
        writeData(ch, 0);
        writeData(ch, 1);
        break;
    case HBFAB_MODE_DMA:
    case HBFAB_MODE_BOUNCE:
        if (reloadDMAEngine(ch, 0) != 0) {
            ado_error("hbfab_TxEnable: readDMAEngine Error");
            break;
        }
        if (reloadDMAEngine(ch, 1) != 0)
            ado_error("hbfab_TxEnable: readDMAEngine Error");
        break;
    default:
        ado_error("hbfab_TxEnable: unknown transfer mode %d", ch->mode);
        break;
    }
    ch->regs->intmask = 0x21;
    ch->regs->intctrl = 0x21;
}

void hbfab_TxDisable(hbfab_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfab_TxEnable: hbfab_channel was NULL");
        return;
    }
    if (ch->flush == 0) {
        TraceEvent(HBFAB_TRACE, 0, "AUDIO - hbfab_TxDisable");
        ch->regs->intctrl = 0;
        ch->regs->intmask = 0xe1;
        if (ch->dma != -1)
            pciDma_reinit(ch->dmaHandle);
        ch->timestamp = 0;
        ch->regs->ctrl = 4;
        ch->regs->ctrl = ch->ctrlval;
        HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: hbfab_TxDisable: Set control reg to: 0x%0x", ch->ctrlval);
    } else {
        TraceEvent(HBFAB_TRACE, 0, "AUDIO - hbfab_TxDisable waiting for FPGA flush");
        ch->flush = 2;
    }
}

int32_t hbfab_capabilities(hbfab_t *ch, HW_CONTEXT_T *hw, snd_pcm_channel_info_t *info)
{
    int avail = 1;

    if (ch == NULL || info == NULL) {
        ado_error("hbfab_capabilities: NULL pointer detected");
        return 0;
    }
    TraceEvent(HBFAB_TRACE, 1, "hbfab_capabilities");
    if (info->channel == 0 && ch->subchn != NULL)
        avail = 0;
    if (!avail) {
        info->formats = 0;
        info->rates = 0;
        info->min_rate = 0;
        info->max_rate = 0;
        info->min_voices = 0;
        info->max_voices = 0;
        info->min_fragment_size = 0;
        info->max_fragment_size = 0;
        info->max_buffer_size = 0;
        ado_error("hbfab_capabilities: NO_CHANNEL");
    } else {
        info->formats = ch->cap.formats;
        info->rates = ch->cap.rates;
        info->min_rate = ch->cap.min_rate;
        info->max_rate = ch->cap.max_rate;
        info->min_voices = ch->cap.min_voices;
        info->max_voices = ch->cap.max_voices;
        info->max_buffer_size = ch->hostBufSize;
        info->min_fragment_size = 4;
        info->max_fragment_size = ch->hostBufSize / ch->hostPageCount;
        info->transfer_block_size = ch->hostBufSize / ch->hostPageCount;
        info->fragment_align = 4;
    }
    return 0;
}

int32_t hbfab_playback_acquire(hbfab_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T **pc, ado_pcm_config_t *config,
                               ado_pcm_subchn_t *subchn, uint32_t *why_failed)
{
    uint32_t size;
    int32_t fragsize;
    int32_t frags;
    uint32_t flags;
    int ratio;

    if (ch == NULL || config == NULL || why_failed == NULL) {
        ado_error("hbfab_capabilities: NULL pointer detected");
        return 0;
    }
    TraceEvent(HBFAB_TRACE, 1, "hbfab_playback_acquire - Start");
    if (ch->subchn != NULL) {
        *why_failed = SND_PCM_PARAMS_NO_CHANNEL;
        ado_error("hbfab_playback_acquire: error SND_PCM_PARAMS_NO_CHANNEL");
        return EAGAIN;
    }
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: ================================================================");
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: hbfab_playback_acquire fmt=0x%x rate=%d vo=%d spec=0x%08x interl=%d",
                config->format.format, config->format.rate, config->format.voices, config->format.special,
                config->format.interleave);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: config->block frag_size=%d frags_max=%d frags_min=%d frags_total=%d",
                config->mode.block.frag_size, config->mode.block.frags_max, config->mode.block.frags_min,
                config->mode.block.frags_total);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: ================================================================");
    if (config->format.voices != ch->voices) {
        *why_failed = SND_PCM_PARAMS_BAD_VOICES;
        ado_error("HBFAB: SND_PCM_PARAMS_BAD_VOICES requested=%d required=%d", config->format.voices, ch->voices);
        return EINVAL;
    }
    ch->reqVoices = config->format.voices;
    if (config->mode.block.frags_max <= 0)
        frags = 1;
    else
        frags = config->mode.block.frags_max;
    if (config->mode.block.frag_size <= 0) {
        fragsize = ch->hostPageSize;
        frags = 1;
    } else {
        fragsize = config->mode.block.frag_size;
    }
    size = fragsize * frags;
    if (size > ch->hostBufSize / ch->hostPageCount) {
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFAB: requested fragsize to large=%d (hostPageSize=%d)", size, ch->hostBufSize / ch->hostPageCount);
        return EINVAL;
    }
    if (size > ch->fpgaPageSize) {
        ch->hostFragCount = size / ch->fpgaPageSize + (size % ch->fpgaPageSize != 0);
        ch->hostFragSize = size / ch->hostFragCount;
    } else {
        ch->hostFragCount = 1;
        ch->hostFragSize = size;
    }
    if (size != size / ch->hostFragCount * ch->hostFragCount) {
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFAB: hostBuffer size=%d is not dividable by %d", size, ch->hostFragCount);
        return EINVAL;
    }
    if (size < 16) {
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFAB: hostBuffer size=%d is to small (min = %d)", size, 16);
        return EINVAL;
    }
    if (ch->hostFragSize % (config->format.voices * 2) != 0) {
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFAB: hostBuffer size=%d is not alligned to %d (%d voices of %d bytes)", ch->hostFragSize,
                  config->format.voices * 2, config->format.voices, 2);
        return EINVAL;
    }
    config->mode.block.frag_size = ch->hostFragSize * ch->hostFragCount;
    config->mode.block.frags_max = ch->hostPageCount > 1 ? ch->hostPageCount - 1 : 1;
    config->mode.block.frags_min = config->mode.block.frags_max;
    config->mode.block.frags_total = config->mode.block.frags_max + 1;
    ch->hostPageSize = config->mode.block.frag_size;
    if (ch->mode == HBFAB_MODE_BOUNCE) {
        ch->bounceFrag = ch->hostFragSize;
        ch->bounceAlign = ch->bounceFrag & 31 ? ch->bounceFrag / 32 * 32 + 32 : ch->bounceFrag;
        ch->bounceCount = ch->hostFragCount;
        HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: bounceBuffer=%d alligned to %d cnt=%d hfrags=%d", ch->bounceFrag,
                    ch->bounceAlign, ch->bounceCount, ch->hostFragSize);
    }
    if (ch->regs->features & 8) {
        ch->regs->level = ch->hostFragSize >> 2;
    } else if (ch->fpgaPageSize != ch->hostFragSize) {
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFAB: no buffer resize suport in FPGA (got %d, need %d)", ch->hostFragSize, ch->fpgaPageSize);
        return EINVAL;
    }
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: set values fmt=0x%x rate=%d vo=%d spec=0x%08x interl=0x%x",
                config->format.format, config->format.rate, config->format.voices, config->format.special,
                config->format.interleave);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: config->block frag_size=%d frags_max=%d frags_min=%d frags_total=%d",
                config->mode.block.frag_size, config->mode.block.frags_max, config->mode.block.frags_min,
                config->mode.block.frags_total);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: hostFragCount=%d hostFragSize=%d hostPageCount=%d hostPageSize=%d",
                ch->hostFragCount, ch->hostFragSize, ch->hostPageCount, ch->hostPageSize);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: ================================================================");
    ratio = ch->rate / config->format.rate;
    switch (ratio) {
    case 4:
        ch->ctrlval = 3;
        break;
    case 2:
        ch->ctrlval = 1;
        break;
    case 1:
        ch->ctrlval = 0;
        break;
    default:
        *why_failed = SND_PCM_PARAMS_BAD_RATE;
        ado_error("HBFAB: Error=>SND_PCM_PARAMS_BAD_RATE");
        return EINVAL;
    }
    ch->regs->ctrl = ch->ctrlval;
    flags = ch->mode == HBFAB_MODE_DMA ? ADO_SHM_DMA_SAFE : 0x200000;
    if (ado_pcm_buf_map(config, ch->hostPhys, ch->hostPageSize * ch->hostPageCount, flags) == NULL)
        ado_error("HBFAB: ado_pcm_buf_map() failed (%s)", strerror(errno));
    ch->hostVirt = config->dmabuf.addr;
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: dmabuf: p=0x%08llx v=0x%08x size=%d Host: p=0x%08x (%d) flags=0x%x",
                config->dmabuf.phys_addr, config->dmabuf.addr, config->dmabuf.size, ch->hostPhys,
                ch->hostPageSize * ch->hostPageCount, flags);
    HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: bounce: phys=0x%08x virt=0x%08x (%d)", ch->bouncePhys, ch->bounceVirt,
                ch->bounceSize);
    if ((config->dmabuf.size & 0xfff) == 0 && ch->hostPageSize * ch->hostPageCount > config->dmabuf.size) {
        ado_error("HBFAB: dmabuf size=%d to small (requested=%d)", config->dmabuf.size,
                  ch->hostPageSize * ch->hostPageCount);
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_pcm_buf_free(config);
        return EINVAL;
    }
    memset(config->dmabuf.addr, 0, ch->hostPageSize * ch->hostPageCount);
    ch->subchn = subchn;
    ch->totalBytes = 0;
    ch->debugPos = 0;
    return EOK;
}

int32_t hbfab_playback_release(hbfab_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    if (ch != NULL) {
        ado_pcm_buf_free(config);
        ch->subchn = NULL;
    } else {
        ado_error("hbfab_playback_release: NULL pointer detected");
    }
    return 0;
}

int32_t hbfab_prepare(hbfab_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    if (ch == NULL) {
        ado_error("hbfab_prepare: NULL pointer detected");
        return 0;
    }
    TraceEvent(HBFAB_TRACE, 1, "hbfab_prepare");
    ch->bounceIdx = 0;
    ch->curPage = 0;
    ch->curFrag = 0;
    ch->position = 0;
    ch->timestamp = 0;
    if (ch->dma != -1) {
        pciDma_reinit(ch->dmaHandle);
        ch->regs->ctrl = 4;
        ch->regs->ctrl = ch->ctrlval;
    }
    return 0;
}

int32_t hbfab_reconstitute(hbfab_t *ch, ado_pcm_config_t *config, int8_t *dmaptr, size_t size)
{
    uint32_t *dst;
    uint32_t i;
    uint32_t n;
    uint32_t total;
    uint32_t skip;

    if (ch == NULL || dmaptr == NULL) {
        ado_error("hbfab_reconstitute: NULL pointer detected");
        return EINVAL;
    }
    TraceEvent(HBFAB_TRACE, size, "AUDIO - hbfab_reconstitute - Start");
    if (ch->mode == HBFAB_MODE_COPY) {
        return 0;
    } else if (ch->mode == HBFAB_MODE_BOUNCE) {
        n = 0;
        dst = (uint32_t *)ch->bounceVirt;
        total = ch->bounceFrag * ch->bounceCount;
        skip = ch->bounceAlign - ch->bounceFrag;
        for (i = 0; i < total; i += 4) {
            *dst = *(uint32_t *)dmaptr;
            n += 4;
            if (n >= ch->bounceFrag) {
                dst = (uint32_t *)((uint8_t *)dst + skip);
                n = 0;
            }
            dmaptr += 4;
            dst++;
        }
    }
    return 0;
}

int32_t hbfab_trigger(hbfab_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, uint32_t cmd)
{
    if (cmd == ADO_PCM_TRIGGER_GO) {
        TraceEvent(HBFAB_TRACE, cmd, "hbfab_trigger GO");
        hbfab_TxEnable(ch);
    } else {
        TraceEvent(HBFAB_TRACE, 1, "hbfab_trigger STOP or other");
        hbfab_TxDisable(ch);
    }
    return 0;
}

uint32_t hbfab_position(hbfab_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    uint32_t pos;

    if (ch != NULL) {
        pos = ch->position;
    } else {
        ado_error("hbfab_position: NULL pointer detected");
        pos = 0;
    }
    return pos;
}

#define HBFAB_CHANNEL_FUNCS(n) \
    void hbfab_TxEnable_##n(void) \
    { \
        hbfab_TxEnable(hbfabChannel[n]); \
    } \
    void hbfab_TxDisable_##n(void) \
    { \
        hbfab_TxDisable(hbfabChannel[n]); \
    } \
    int32_t hbfab_capabilities_##n(HW_CONTEXT_T *hw, snd_pcm_channel_info_t *info) \
    { \
        return hbfab_capabilities(hbfabChannel[n], hw, info); \
    } \
    int32_t hbfab_playback_acquire_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T **pc, ado_pcm_config_t *config, \
                                       ado_pcm_subchn_t *subchn, uint32_t *why_failed) \
    { \
        return hbfab_playback_acquire(hbfabChannel[n], hw, pc, config, subchn, why_failed); \
    } \
    int32_t hbfab_playback_release_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfab_playback_release(hbfabChannel[n], hw, pc, config); \
    } \
    int32_t hbfab_prepare_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfab_prepare(hbfabChannel[n], hw, pc, config); \
    } \
    int32_t hbfab_trigger_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, uint32_t cmd) \
    { \
        return hbfab_trigger(hbfabChannel[n], hw, pc, cmd); \
    } \
    uint32_t hbfab_position_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfab_position(hbfabChannel[n], hw, pc, config); \
    } \
    int32_t hbfab_reconstitute_##n(ado_pcm_config_t *config, int8_t *dmaptr, size_t size) \
    { \
        return hbfab_reconstitute(hbfabChannel[n], config, dmaptr, size); \
    }

HBFAB_CHANNEL_FUNCS(0)
HBFAB_CHANNEL_FUNCS(1)
HBFAB_CHANNEL_FUNCS(2)
HBFAB_CHANNEL_FUNCS(3)
HBFAB_CHANNEL_FUNCS(4)
HBFAB_CHANNEL_FUNCS(5)
HBFAB_CHANNEL_FUNCS(6)
HBFAB_CHANNEL_FUNCS(7)
HBFAB_CHANNEL_FUNCS(8)
HBFAB_CHANNEL_FUNCS(9)

#define HBFAB_PLAY_FUNCS(n) \
    { hbfab_capabilities_##n, hbfab_playback_acquire_##n, hbfab_playback_release_##n, hbfab_prepare_##n, \
      hbfab_trigger_##n, hbfab_position_##n, hbfab_reconstitute_##n }

ado_pcm_hw_t play_funcs_cnl[HBFAB_MAX_CHANNELS] = {
    HBFAB_PLAY_FUNCS(0), HBFAB_PLAY_FUNCS(1), HBFAB_PLAY_FUNCS(2), HBFAB_PLAY_FUNCS(3), HBFAB_PLAY_FUNCS(4),
    HBFAB_PLAY_FUNCS(5), HBFAB_PLAY_FUNCS(6), HBFAB_PLAY_FUNCS(7), HBFAB_PLAY_FUNCS(8), HBFAB_PLAY_FUNCS(9),
};

int hbfab_init_channel(hbfab_t *ch, char *name)
{
    if (ch == NULL || name == NULL) {
        ado_error("hbfab_init_channel: NULL pointer detected");
        return 0;
    }
    if (ch->hostBufSize == 0) {
        ado_error("hbfab_init_channel: skip for zero len buffer (%s)", name);
        return 0;
    }
    switch (ch->mode) {
    case HBFAB_MODE_BOUNCE:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->bounceSize = ch->hostBufSize / ch->hostPageCount;
        ch->bounceVirt = mmap(NULL, ch->bounceSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->hostPhys = memPhys(ch->hostVirt);
        ch->bouncePhys = memPhys(ch->bounceVirt);
        break;
    case HBFAB_MODE_DMA:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->hostPhys = memPhys(ch->hostVirt);
        HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: init_channel (%s): virt=0x%08x phys=0x%08x (%d)", name, ch->hostVirt,
                    ch->hostPhys, ch->hostBufSize);
        break;
    case HBFAB_MODE_COPY:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->hostPhys = memPhys(ch->hostVirt);
        break;
    }
    ch->cap.max_fragsize = ch->hostBufSize;
    ch->cap.max_dma_size = ch->hostBufSize;
    return 0;
}

static int32_t hbfab_my_mixer(ado_card_t *card, HW_CONTEXT_T *hw);

int32_t ctrl_init(HW_CONTEXT_T **hw_context, ado_card_t *card, char *args)
{
    int dma[HBFAB_MAX_CHANNELS];
    int irq[HBFAB_MAX_CHANNELS];
    int pagesize[HBFAB_MAX_CHANNELS];
    int pages[HBFAB_MAX_CHANNELS];
    int irqUsed[HBFAB_MAX_CHANNELS];
    uint8_t flush[HBFAB_MAX_CHANNELS];
    uint8_t fix[HBFAB_MAX_CHANNELS];
    char shmName[256];
    char *value;
    HW_CONTEXT_T *hw;
    int dmaAllocated;
    pcidma_chan_t *dmaHandle = NULL;
    const pcidma_module_info_t *moduleInfo;
    int i, j, n, found, err;
    static char *opts[] = { "vid", "did", "device", "int", "dma", "base", "noninterleave", "mode", "pagesize",
                            "watchdog", "debug", "pages", "flush", "fix", NULL };

    hbSlogProcessStart();
    hb_slogf_info("Label: %s QNX: %s Built: %s", get_QNX_info("PLABEL"), get_QNX_info("QNX_LABEL"),
                  get_QNX_info("DATE"));
    for (i = 0; signals[i]; i++) {
        if (signal(signals[i], signalHandler) == SIG_ERR)
            hb_slogf_error("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno,
                           strerror(errno));
    }
    if (hw_context == NULL) {
        ado_error("ctrl_init: NULL pointer detected");
        return -1;
    }
    for (i = 0; i < HBFAB_MAX_CHANNELS; i++) {
        hbfabChannel[i] = NULL;
        optBaseAddr[i] = 0;
        optDeviceName[i][0] = 0;
        optMode[i] = HBFAB_MODE_COPY;
        dma[i] = -1;
        irq[i] = -1;
        irqUsed[i] = -1;
        optNoninterleave[i] = 0;
        pages[i] = 2;
        pagesize[i] = 0x2000;
        optDebug[i] = 0;
        flush[i] = 0;
        fix[i] = 0;
    }
    availChannelCount = 0;

    while (args && *args) {
        switch (getsubopt(&args, opts, &value)) {
        case 0:
            vendorId = (uint16_t)strtol(value, NULL, 0);
            break;
        case 1:
            deviceId = (uint16_t)strtol(value, NULL, 0);
            break;
        case 2:
            if (availChannelCount < HBFAB_MAX_CHANNELS) {
                if (strlen(value) > HBFAB_DEVICE_NAME_LEN - 1)
                    ado_error("HBFAB: Device name (%s) to long, it will be truncated", value);
                strncpy(optDeviceName[availChannelCount], value, HBFAB_DEVICE_NAME_LEN - 1);
                optDeviceName[availChannelCount][HBFAB_DEVICE_NAME_LEN - 1] = 0;
                availChannelCount++;
            } else {
                ado_error("HBFAB: Ignoring device=%s (max channels = %d)", value, HBFAB_MAX_CHANNELS);
            }
            break;
        case 3:
            if (availChannelCount == 0) {
                ado_error("HBFAB: int option (%s) without previous device option found", value);
                break;
            }
            irq[availChannelCount - 1] = (uint16_t)strtol(value, NULL, 0);
            break;
        case 4:
            if (availChannelCount == 0) {
                ado_error("HBFAB: dma option (%s) without previous device option found", value);
                break;
            }
            dma[availChannelCount - 1] = (uint16_t)strtol(value, NULL, 0);
            break;
        case 5:
            if (availChannelCount == 0) {
                ado_error("HBFAB: base option (%s) without previous device option found", value);
                break;
            }
            optBaseAddr[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 6:
            if (availChannelCount == 0) {
                ado_error("HBFAB: noninterleave option (%s) without previous device option found", value);
                break;
            }
            optNoninterleave[availChannelCount - 1] = 1;
            break;
        case 7:
            if (availChannelCount == 0) {
                ado_error("HBFAB: mode option (%s) without previous device option found", value);
                break;
            }
            if (strncmp(value, "dma", 3) == 0) {
                optMode[availChannelCount - 1] = HBFAB_MODE_DMA;
            } else if (strncmp(value, "copy", 4) == 0) {
                optMode[availChannelCount - 1] = HBFAB_MODE_COPY;
            } else if (strncmp(value, "bounce", 3) == 0) {
                optMode[availChannelCount - 1] = HBFAB_MODE_BOUNCE;
            } else {
                ado_error("HBFAB: unknown mode option found (%s)", value);
                return -1;
            }
            break;
        case 8:
            if (availChannelCount == 0) {
                ado_error("HBFAB: page size option (%s) without previous device option found", value);
                break;
            }
            pagesize[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 9:
            optWatchdog = 1;
            break;
        case 10:
            if (availChannelCount == 0) {
                ado_error("HBFAB: debug option (%s) without previous device option found", value);
                break;
            }
            optDebug[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 11:
            if (availChannelCount == 0) {
                ado_error("HBFAB: pages option (%s) without previous device option found", value);
                break;
            }
            pages[availChannelCount - 1] = strtol(value, NULL, 0);
            if (pages[availChannelCount - 1] < 2) {
                ado_error("HBFAB: pages option (%s) to small, must be at least 2. Setting to 2", value);
                pages[availChannelCount - 1] = 2;
            }
            break;
        case 12:
            if (availChannelCount == 0) {
                ado_error("HBFAB: flush option (%s) without previous device option found", value);
                break;
            }
            flush[availChannelCount - 1] = 1;
            break;
        case 13:
            if (availChannelCount == 0) {
                ado_error("HBFAB: fix option (%s) without previous device option found", value);
                break;
            }
            fix[availChannelCount - 1] = 1;
            break;
        }
    }
    if (availChannelCount == 0) {
        ado_error("HBFAB: No devices specified, use device options");
        return -1;
    }

    if ((hw = calloc(1, sizeof(HW_CONTEXT_T))) == NULL) {
        ado_error("HBFAB: Unable to allocate memory for hbfab (%s)", strerror(errno));
        return -1;
    }
    for (i = 0; i < availChannelCount; i++) {
        if ((hbfabChannel[i] = calloc(1, sizeof(hbfab_t))) == NULL) {
            ado_error("HBFAB: Unable to allocate memory for hbfab number %d (%s)", i, strerror(errno));
            free(hw);
            return -1;
        }
    }
    *hw_context = hw;

    if (hwAttach(vendorId, deviceId) == 0) {
        ado_card_set_shortname(card, "hbfab");
        ado_card_set_longname(card, "harman becker fpga audio buffer", 0);
    } else {
        ado_error("HBFAB: Unable to detect PCI device (%s)", strerror(errno));
        free(hw);
        for (i = 0; i < availChannelCount; i++)
            free(hbfabChannel[i]);
        return -1;
    }

    if (pciDma_init(7, 4))
        ado_error("HBFAB: unnable to attach to DMA controller");

    for (i = 0; i < availChannelCount; i++) {
        if (ado_mutex_init(&hbfabChannel[i]->hw_lock))
            ado_error("HBFAB: cound not initialise hw_lock mutex");
        hbfabChannel[i]->base = mapDeviceWindow(optBaseAddr[i], 0x10000);
        hbfabChannel[i]->regs = (hbfab_regs_t *)((char *)hbfabChannel[i]->base + 0x8000);
        hbfabChannel[i]->fpgaPageSize = (hbfabChannel[i]->regs->pagesize << 8) >> 2;
        hbfabChannel[i]->hostFragSize = hbfabChannel[i]->fpgaPageSize;
        hbfabChannel[i]->present = 1;
        hbfabChannel[i]->mode = optMode[i];
        hbfabChannel[i]->irq = irq[i];
        hbfabChannel[i]->dma = dma[i];
        hbfabChannel[i]->hostFragCount =
            pagesize[i] > hbfabChannel[i]->fpgaPageSize ? pagesize[i] / hbfabChannel[i]->fpgaPageSize : 1;
        hbfabChannel[i]->hostPageSize = hbfabChannel[i]->hostFragCount * hbfabChannel[i]->fpgaPageSize;
        hbfabChannel[i]->hostPageCount = pages[i];
        hbfabChannel[i]->hostBufSize = hbfabChannel[i]->hostPageSize * hbfabChannel[i]->hostPageCount;
        hbfabChannel[i]->noninterleave = optNoninterleave[i];
        ado_error("HBFAB: Port %s fpgaPageSize=%d hostPageSize=%d hostPageCount=%d hostBufSize=%d",
                  optDeviceName[i], hbfabChannel[i]->fpgaPageSize, hbfabChannel[i]->hostPageSize,
                  hbfabChannel[i]->hostPageCount, hbfabChannel[i]->hostBufSize);
        hbfab_reset(hbfabChannel[i]);
        hbfabChannel[i]->features = hbfabChannel[i]->regs->features;
        switch (hbfabChannel[i]->features & 0xc0) {
        case 0x80:
            hbfabChannel[i]->voices = 2;
            break;
        case 0x00:
        case 0x40:
            hbfabChannel[i]->voices = 1;
            break;
        default:
            HBFAB_DEBUG(DB_LVL_DRIVER, "HBFAB: Channel has invalid features");
            switch (ado_mutex_destroy(&hbfabChannel[i]->hw_lock)) {
            case EOK:
                break;
            case EINVAL:
                HBFAB_DEBUG(DB_LVL_DRIVER, "HBFAB: invalid hw_lock mutex, can not destroy");
                break;
            case EBUSY:
                HBFAB_DEBUG(DB_LVL_DRIVER, "HBFAB: hw_lock mutex is busy, can not destroy");
                break;
            default:
                HBFAB_DEBUG(DB_LVL_DRIVER, "HBFAB: ado_mutex_destroy returned with an unknown error code");
                break;
            }
            return -1;
        }
        switch ((hbfabChannel[i]->features >> 1) & 3) {
        case 0:
            hbfabChannel[i]->rate = 44100;
            break;
        case 1:
            hbfabChannel[i]->rate = 22050;
            break;
        case 2:
            hbfabChannel[i]->rate = 11025;
            break;
        default:
            ado_error("HBFAB: Channel has invalid Bitrate");
            break;
        }
        hbfabChannel[i]->cap.max_voices = hbfabChannel[i]->voices;
        hbfabChannel[i]->cap.min_voices = hbfabChannel[i]->voices;
        hbfabChannel[i]->cap.chn_flags =
            SND_PCM_CHNINFO_BLOCK | SND_PCM_CHNINFO_STREAM | SND_PCM_CHNINFO_BLOCK_TRANSFER;
        hbfabChannel[i]->cap.chn_flags |=
            optNoninterleave[i] ? SND_PCM_CHNINFO_NONINTERLEAVE : SND_PCM_CHNINFO_INTERLEAVE;
        hbfabChannel[i]->cap.formats = SND_PCM_FMT_S16_LE | SND_PCM_FMT_SPECIAL;
        if (!fix[i]) {
            hbfabChannel[i]->cap.rates = SND_PCM_RATE_CONTINUOUS;
            hbfabChannel[i]->cap.min_rate = 11025;
            hbfabChannel[i]->cap.max_rate = 44100;
        } else {
            switch (hbfabChannel[i]->rate) {
            case 44100:
                hbfabChannel[i]->cap.rates = SND_PCM_RATE_44100;
                break;
            case 22050:
                hbfabChannel[i]->cap.rates = SND_PCM_RATE_22050;
                break;
            case 11025:
                hbfabChannel[i]->cap.rates = SND_PCM_RATE_11025;
                break;
            default:
                ado_error("HBFAB: Internal Bitrate error");
                break;
            }
            hbfabChannel[i]->cap.min_rate = hbfabChannel[i]->rate;
            hbfabChannel[i]->cap.max_rate = hbfabChannel[i]->rate;
        }
        hbfabChannel[i]->cap.min_fragsize = 4;
        hbfabChannel[i]->cap.max_fragsize = hbfabChannel[i]->hostPageSize;
        hbfabChannel[i]->cap.max_dma_size = hbfabChannel[i]->hostPageSize;
        hbfabChannel[i]->cap.max_frags = 0;
        hbfabChannel[i]->flush = flush[i];
        HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: === Channel %d (%s) configuration ===", i, optDeviceName[i]);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.formats      = 0x%08x", hbfabChannel[i]->cap.formats);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.rates        = 0x%08x", hbfabChannel[i]->cap.rates);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.min_rate     = %d", hbfabChannel[i]->cap.min_rate);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.max_rate     = %d", hbfabChannel[i]->cap.max_rate);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.min_voices   = %d", hbfabChannel[i]->cap.min_voices);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.max_voices   = %d", hbfabChannel[i]->cap.max_voices);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.min_fragsize = %d", hbfabChannel[i]->cap.min_fragsize);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.max_fragsize = %d", hbfabChannel[i]->cap.max_fragsize);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.max_dma_size = %d", hbfabChannel[i]->cap.max_dma_size);
        HBFAB_DEBUG(DB_LVL_PCM, "       capabilities.max_frags    = %d", hbfabChannel[i]->cap.max_frags);
        HBFAB_DEBUG(DB_LVL_PCM, "       Channel dma transfer size = 0x%08x", hbfabChannel[i]->fpgaPageSize);
        HBFAB_DEBUG(DB_LVL_PCM, "       Channel Feature Register  = 0x%04x", hbfabChannel[i]->features);
        HBFAB_DEBUG(DB_LVL_PCM, "       Channel Rate              = %d", hbfabChannel[i]->rate);
    }

    for (i = 0; i < availChannelCount; i++) {
        if (hbfab_init_channel(hbfabChannel[i], optDeviceName[i]))
            ado_error("HBFAB: Cound not initalise channel %d", i);
        hbfabChannel[i]->debugSize = optDebug[i];
        hbfabChannel[i]->debugPos = 0;
        if (hbfabChannel[i]->debugSize > 0) {
            sprintf(shmName, "/HBFAB_%s", optDeviceName[i]);
            shm_unlink(shmName);
            hbfabChannel[i]->debugFd = shm_open(shmName, O_RDWR | O_CREAT, 0777);
            if (hbfabChannel[i]->debugFd == -1) {
                fprintf(stderr, "Open debug shared memory failed:%s\n", strerror(errno));
                return -1;
            }
            if (ftruncate(hbfabChannel[i]->debugFd, hbfabChannel[i]->debugSize) == -1) {
                fprintf(stderr, "Debug ftruncate failed: %s\n", strerror(errno));
                return -1;
            }
            hbfabChannel[i]->debugVirt =
                mmap(0, hbfabChannel[i]->debugSize, PROT_READ | PROT_WRITE, MAP_SHARED, hbfabChannel[i]->debugFd, 0);
            if (hbfabChannel[i]->debugVirt == MAP_FAILED) {
                fprintf(stderr, "Debug mmap failed: %s\n", strerror(errno));
                return -1;
            }
            ado_error("HBFAB: debug memory for %s is at addr 0x%08x phys=0x%08x (%d)", optDeviceName[i],
                      hbfabChannel[i]->debugVirt, memPhys(hbfabChannel[i]->debugVirt), hbfabChannel[i]->debugSize);
        }
    }

    for (i = 0; i < availChannelCount; i++) {
        found = 0;
        if (hbfabChannel[i]->irq == -1)
            continue;
        for (j = 0; j < availChannelCount; j++) {
            if (irqUsed[j] == hbfabChannel[i]->irq) {
                found = 1;
                break;
            }
        }
        if (found)
            continue;
        irqUsed[i] = hbfabChannel[i]->irq;
        if (ado_attach_interrupt(card, hbfabChannel[i]->irq, hbfab_interrupt, hw) != 0) {
            ado_error("HBFAB: Unable to attach interrupt %d (%s)...Terminating driver", hbfabChannel[i]->irq,
                      strerror(errno));
            free(hw);
            for (i = 0; i < availChannelCount; i++) {
                int ret;

                if ((ret = ado_mutex_destroy(&hbfabChannel[i]->hw_lock)) != 0)
                    ado_error("HBFAB: ctrl_init: Unable to destroy mutex (%s)", strerror(ret));
                free(hbfabChannel[i]);
            }
            return -1;
        }
        HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: Attach Interrupt %d on device %d", hbfabChannel[i]->irq, i);
    }

    moduleInfo = pciDma_moduleInfo();
    for (n = 0; n < moduleInfo->hw[0]->nchan; n++) {
        dmaAllocated = 0;
        for (i = 0; i < availChannelCount; i++) {
            if (hbfabChannel[i]->dma > moduleInfo->hw[0]->nchan) {
                ado_error("HBFAB: DMA Engine does not support channel number %d (max=%d)", hbfabChannel[i]->dma,
                          moduleInfo->hw[0]->nchan);
                pciDma_fini();
                free(hw);
                for (i = 0; i < availChannelCount; i++) {
                    int ret;

                    if ((ret = ado_mutex_destroy(&hbfabChannel[i]->hw_lock)) != 0)
                        ado_error("HBFAB: ctrl_init, Mutex can not be destroeyed (%s)", strerror(ret));
                    free(hbfabChannel[i]);
                }
                return -1;
            }
            if (hbfabChannel[i]->dma != n)
                continue;
            if (!dmaAllocated) {
                dmaHandle = pciDma_alloc(hbfabChannel[i]->dma);
                hbfabChannel[i]->dmaHandle = dmaHandle;
                dmaAllocated = 1;
                HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: Attach DMA Channel %d to 0x%08x on device %d", hbfabChannel[i]->dma,
                            hbfabChannel[i]->dmaHandle, i);
            } else {
                hbfabChannel[i]->dmaHandle = dmaHandle;
                HBFAB_DEBUG(DB_LVL_PCM, "HBFAB: ReAttach DMA Channel %d to 0x%08x on device %d",
                            hbfabChannel[i]->dma, hbfabChannel[i]->dmaHandle, i);
            }
            if (hbfabChannel[i]->mode == HBFAB_MODE_DMA || hbfabChannel[i]->mode == HBFAB_MODE_BOUNCE) {
                if (pciDma_useCpuBaseAddr(hbfabChannel[i]->dmaHandle) == 1)
                    hbfabChannel[i]->dmaAddr = pci_info.CpuBaseAddress[0] + optBaseAddr[i];
                else
                    hbfabChannel[i]->dmaAddr = pci_info.PciBaseAddress[0] + optBaseAddr[i];
            }
        }
    }

    err = 0;
    for (i = 0; i < availChannelCount; i++) {
        err |= ado_pcm_create(card, optDeviceName[i], 1, optDeviceName[i], 1, &hbfabChannel[i]->cap,
                              &play_funcs_cnl[i], 0, NULL, NULL, &hbfabChannel[i]->pcm);
        if (!err) {
            ado_error("HBFAB: Port %s mapped at 0x%08x (%d) IRQ=%d DMA=%d v=%d r=%d mode=%s hostBufSize=%d flush=%d fix=%d",
                      optDeviceName[i], hbfabChannel[i]->dmaAddr, hbfabChannel[i]->fpgaPageSize, irq[i],
                      hbfabChannel[i]->dma, hbfabChannel[i]->cap.max_voices, hbfabChannel[i]->rate,
                      TRANSFER_MODES[hbfabChannel[i]->mode], hbfabChannel[i]->hostBufSize, hbfabChannel[i]->flush,
                      fix[i]);
            fpga_show_modulversion(hbfabChannel[i]->regs);
        }
    }
    if (err) {
        ado_error("HBFAB: Unable to create pcm devices (%s)\n", strerror(errno));
        free(hw);
        for (i = 0; i < availChannelCount; i++) {
            int ret;

            if ((ret = ado_mutex_destroy(&hbfabChannel[i]->hw_lock)) != 0)
                ado_error("HBFAB: ctrl_init, Mutex can not be destroeyed (%s)", strerror(ret));
            free(hbfabChannel[i]);
        }
        return -1;
    }

    for (i = 0; i < availChannelCount; i++) {
        if ((err = ado_pcm_symname(hbfabChannel[i]->pcm, 0, optDeviceName[i])) != 0)
            printf("HBFAB: opened (%s) with err=%d\n", optDeviceName[i], err);
    }

    if (hbfab_my_mixer(card, hw)) {
        ado_error("HBFAB: Unable to create mixer\n");
        free(hw);
        for (i = 0; i < availChannelCount; i++) {
            int ret;

            if ((ret = ado_mutex_destroy(&hbfabChannel[i]->hw_lock)) != 0)
                ado_error("HBFAB: ctrl_init, Mutex can not be destroeyed (%s)", strerror(ret));
            free(hbfabChannel[i]);
        }
        return -1;
    }

    for (i = 0; i < availChannelCount; i++) {
        ado_mixer_delement_t *elem = ado_mixer_find_element(hw->mixer, SND_MIXER_ETYPE_PLAYBACK1, "FAB control", 0);
        ado_mixer_dgroup_t *group = ado_mixer_find_group(hw->mixer, "FAB control", 0);
        ado_pcm_chn_mixer(hbfabChannel[i]->pcm, ADO_PCM_CHANNEL_PLAYBACK, hw->mixer, elem, group);
    }

    if (optWatchdog == 1) {
        if (pthread_create(NULL, NULL, hbfab_watchdog, NULL)) {
            ado_error("HBFAB: Watchdog Thread creation error");
            return -1;
        }
    }
    if (ado_mutex_init(&intLock)) {
        ado_error("HBFAB: Can not create intLock Mutex");
        return -1;
    }
    return 0;
}

int32_t ctrl_destroy(HW_CONTEXT_T *hw)
{
    int i;

    ado_error("HBFAB: driver terminated");
    free(hw);
    for (i = 0; i < availChannelCount; i++)
        free(hbfabChannel[i]);
    for (i = 0; i < availChannelCount; i++) {
        if (hbfabChannel[i]->dma != -1) {
            pciDma_fini();
            break;
        }
    }
    return 0;
}

void hbfab_reset(hbfab_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfab_reset: NULL pointer detected");
        return;
    }
    ch->regs->ctrl |= 4;
    ch->regs->ctrl = 0;
    ch->regs->intctrl = 0;
    ch->regs->intclear = 0xe1;
    ch->debugPos = 0;
}

void hbfab_interrupt(HW_CONTEXT_T *hw, int32_t irq)
{
    int i;
    uint8_t status;

    pthread_mutex_lock(&intLock);
    for (i = 0; i < availChannelCount; i++) {
        status = hbfabChannel[i]->regs->intmask;
        if (status == 0)
            continue;
        hbfabChannel[i]->regs->intmask = status;
        if (status & 0x20) {
            TraceEvent(HBFAB_TRACE, status, "AUDIO - int status BUFFER_UNDERRUN");
            if (hbfabChannel[i]->flush != 2) {
                hbfabChannel[i]->regs->ctrl = 4;
                hbfabChannel[i]->regs->ctrl = hbfabChannel[i]->ctrlval;
                ado_error("hbfab_interrupt: buffer underrun on port %d", i);
                pciDma_dumpState(hbfabChannel[i]->dmaHandle, "HBFAB - DMA engine has error status");
            } else {
                TraceEvent(HBFAB_TRACE, 0, "AUDIO - interrupt - flush FPGA done");
                hbfabChannel[i]->regs->intctrl = 0;
                hbfabChannel[i]->regs->intmask = 0xe1;
                hbfabChannel[i]->timestamp = 0;
                hbfabChannel[i]->regs->ctrl = 4;
                hbfabChannel[i]->regs->ctrl = hbfabChannel[i]->ctrlval;
            }
        }
        if (status & 1) {
            TraceEvent(HBFAB_TRACE, status, "AUDIO - int status DATA_REQUEST");
            switch (hbfabChannel[i]->mode) {
            case HBFAB_MODE_COPY:
                if (hbfabChannel[i]->flush != 2)
                    writeData(hbfabChannel[i], 1);
                break;
            case HBFAB_MODE_DMA:
            case HBFAB_MODE_BOUNCE:
                if (hbfabChannel[i]->flush != 2 && reloadDMAEngine(hbfabChannel[i], 1))
                    ado_error("hbfab_interrupt: readDMAEngine Error");
                break;
            default:
                ado_error("hbfab_interrupt: unknown transfer mode %d", hbfabChannel[i]->mode);
                break;
            }
        }
    }
    pthread_mutex_unlock(&intLock);
}

void writeData(hbfab_t *ch, char page)
{
    uint32_t *dst;
    uint32_t *src;
    uint32_t n;

    if (ch == NULL) {
        ado_error("writeData: NULL pointer detected");
        return;
    }
    if (ch->debugSize > 0 && ch->debugPos < ch->debugSize) {
        dst = (uint32_t *)((uint8_t *)ch->debugVirt + ch->debugPos);
        src = (uint32_t *)(ch->hostVirt + ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize);
        TraceEvent(HBFAB_TRACE, ch->hostFragSize / 4, "Audio Debug data write");
        for (n = ch->hostFragSize / 4; n != 0; n--) {
            *dst++ = *src++;
            ch->debugPos += 4;
            if (ch->debugPos >= ch->debugSize) {
                printf("Wrote %d bytes of debug data\n", ch->debugPos);
                break;
            }
        }
    }
    dst = (uint32_t *)ch->base;
    src = (uint32_t *)(ch->hostVirt + ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize);
    TraceEvent(HBFAB_TRACE, 0, "AUDIO - writeData - Start");
    for (n = ch->hostFragSize / 4; n != 0; n--)
        *dst++ = *src++;
    ch->timestamp = time_stamp_us();
    ch->totalBytes += ch->hostFragSize;
    ch->position += ch->hostFragSize;
    if (++ch->curFrag == ch->hostFragCount) {
        ch->curFrag = 0;
        ch->curPage++;
        ch->position = 0;
        if (page == 1) {
            TraceEvent(HBFAB_TRACE, 0, "AUDIO - writeData - dma_interrupt");
            dma_interrupt(ch->subchn);
        }
        if (ch->curPage == ch->hostPageCount) {
            ch->curPage = 0;
            ch->position = 0;
        }
    }
}

int reloadDMAEngine(hbfab_t *ch, char page)
{
    uint32_t *dst;
    uint32_t *src;
    uint32_t n;
    uint32_t addr;
    uint32_t len;
    uint32_t dstAddr;
    uint8_t *p;
    int i;
    int flags = 0;

    if (ch == NULL) {
        ado_error("reloadDMAEngine: NULL pointer detected");
        return 1;
    }
    if (ch->debugSize > 0 && ch->debugPos < ch->debugSize) {
        dst = (uint32_t *)((uint8_t *)ch->debugVirt + ch->debugPos);
        src = (uint32_t *)(ch->hostVirt + ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize);
        TraceEvent(HBFAB_TRACE, ch->hostFragSize / 4, "Audio Debug data write");
        for (n = ch->hostFragSize / 4; n != 0; n--) {
            *dst++ = *src++;
            ch->debugPos += 4;
            if (ch->debugPos >= ch->debugSize) {
                printf("Wrote %d bytes of debug data\n", ch->debugPos);
                break;
            }
        }
    }
    if (pciDma_await(ch->dmaHandle, 1) == ETIMEDOUT) {
        ado_error("HBFAB: DMA engine is not becomming ready 1");
        pciDma_reinit(ch->dmaHandle);
        ch->regs->ctrl = 4;
        ch->regs->ctrl = ch->ctrlval;
        return 1;
    }
    if (ch->mode == HBFAB_MODE_DMA) {
        addr = ch->hostPhys + ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize;
        len = ch->hostFragSize;
    } else if (ch->mode == HBFAB_MODE_BOUNCE) {
        addr = ch->bouncePhys + ch->bounceIdx * ch->bounceAlign;
        p = ch->bounceVirt + ch->bounceIdx * ch->bounceAlign;
        len = ch->bounceFrag;
        for (i = ch->bounceAlign / 32; i != 0; i--) {
            __asm__ __volatile__("ocbp @%0" : : "r"(p));
            p += 32;
        }
    } else {
        ado_error("HBFAB: reloadDMAEngine with unsupported transfer mode (%d) called", ch->mode);
        return 1;
    }
    dstAddr = ch->dmaAddr;
    if (ch->present == 1)
        flags |= 1;
    if (pciDma_start(ch->dmaHandle, flags, addr, dstAddr, len, 0))
        ado_error("HBFAB: unable to start DMA transfer (errno=%d)", errno);
    else
        TraceEvent(HBFAB_TRACE, len, "AUDIO - starting DMA");
    ch->timestamp = time_stamp_us();
    ch->totalBytes += ch->hostFragSize;
    ch->position += ch->hostFragSize;
    if (ch->mode == HBFAB_MODE_DMA) {
        if (++ch->curFrag == ch->hostFragCount) {
            ch->curFrag = 0;
            ch->curPage++;
            if (page == 1) {
                TraceEvent(HBFAB_TRACE, 0, "AUDIO - reloadDMAEngine - dma_interrupt 1");
                dma_interrupt(ch->subchn);
            }
            if (ch->curPage == ch->hostPageCount) {
                ch->curPage = 0;
                ch->position = 0;
            }
        }
    } else if (++ch->bounceIdx == ch->bounceCount) {
        ch->bounceIdx = 0;
        ch->position = 0;
        TraceEvent(HBFAB_TRACE, 0, "AUDIO - reloadDMAEngine - dma_interrupt 2");
        dma_interrupt(ch->subchn);
    }
    return 0;
}

int hwAttach(unsigned int vendor, unsigned int device)
{
    int ret;

    if (fpgaAttach(vendor, device) == 0) {
        ret = 0;
    } else {
        ado_error("HBFAB: Problem attaching to PCI card");
        ret = 1;
    }
    return ret;
}

void *mapDeviceWindow(int offset, uint32_t size)
{
    if (pci_info.BaseAddressSize[0] != 0)
        return mmap_device_memory(0, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS,
                                  pci_info.PciBaseAddress[0] + offset + pci_info.CpuMemTranslation);
    ado_error("HBFAB: Unable to MAP FPGA at 0x%08x + 0x%08x + 0x%08x size 0x%08x", pci_info.PciBaseAddress[0],
              pci_info.CpuMemTranslation, offset, size);
    exit(0);
}

static snd_mixer_voice_t stereo_voices[2] = { { SND_MIXER_VOICE_LEFT, 0 }, { SND_MIXER_VOICE_RIGHT, 0 } };

static int32_t hbfab_mixer_build(HW_CONTEXT_T *hw, ado_mixer_t *mixer);

static int32_t hbfab_my_mixer(ado_card_t *card, HW_CONTEXT_T *hw)
{
    int i;

    if (hw == NULL) {
        ado_error("hbfab_my_mixer: NULL pointer detected");
        return 0;
    }
    TraceEvent(HBFAB_TRACE, 1, "hbfab_my_mixer");
    if (ado_mixer_create(card, "Audio output to HBFAB", &hw->mixer, hw) != 0 || hbfab_mixer_build(hw, hw->mixer) != 0)
        return -1;
    for (i = 0; i < availChannelCount; i++)
        hbfab_reset(hbfabChannel[i]);
    ado_mixer_set_reset_func(hw->mixer, hbfab_mixer_reset);
    return 0;
}

static int32_t hbfab_mixer_build(HW_CONTEXT_T *hw, ado_mixer_t *mixer)
{
    int error = 0;
    ado_mixer_delement_t *pcm;
    ado_mixer_delement_t *output = NULL;
    int32_t pcm_devs = 0;

    if (hw == NULL || mixer == NULL) {
        ado_error("hbfab_my_mixer: NULL pointer detected");
        return -1;
    }
    if ((pcm = ado_mixer_element_pcm1(mixer, "FAB control", SND_MIXER_ETYPE_PLAYBACK1, 1, &pcm_devs)) == NULL)
        error++;
    if (!error && (output = ado_mixer_element_io(mixer, "Output", SND_MIXER_ETYPE_OUTPUT, 0, 2, stereo_voices)) == NULL)
        error++;
    if (!error && ado_mixer_element_route_add(mixer, pcm, output) != 0)
        error++;
    if (!error && (hw->group = ado_mixer_playback_group_create(hw->mixer, "FAB control", SND_MIXER_CHN_MASK_STEREO,
                                                                hw->vol, hw->mute)) == NULL)
        error++;
    if (error)
        return -1;
    return 0;
}

void *hbfab_watchdog(void *arg)
{
    uint64_t now;
    int i;
    int ret;

    for (;;) {
        now = time_stamp_us();
        for (i = 0; i < availChannelCount; i++) {
            if (hbfabChannel[i]->timestamp != 0 && hbfabChannel[i]->timestamp + 250000 < now) {
                if (system("slay ktrace") == -1)
                    ado_error("HBFAB: Watchdog -> Could not spawn slay ktrace");
                ado_error("HBFAB: Watchdog triggered on channel %d", i);
                ado_error("HBFAB: -> status    = 0x%08x", hbfabChannel[i]->regs->status);
                ado_error("HBFAB: -> intstatus = 0x%08x", hbfabChannel[i]->regs->intmask);
                ado_error("HBFAB: -> dmastatus = 0x%08x", pciDma_status(hbfabChannel[i]->dmaHandle));
                hbfabChannel[i]->timestamp = 0;
            }
        }
        if ((ret = delay(250)) != 0)
            ado_error("HBFAB: delay in watchdog was interrupted after %d ms", ret);
    }
}

int32_t hbfab_mixer_reset(MIXER_CONTEXT_T *hw)
{
    return 0;
}

void ctrl_version(int *major, int *minor)
{
    HBFAB_DEBUG(DB_LVL_DRIVER, "HBFAB ctrl_version: %s %s", "Nov 15 2006", "13:21:50");
    if (major == NULL) {
        ado_error("HBFAB: ctrl_version - MyMajor pointer detected");
    } else if (minor == NULL) {
        ado_error("HBFAB: ctrl_version - MyMinor NULL pointer detected");
    } else {
        *major = 4;
        *minor = 1;
    }
}

uint32_t memPhys(void *addr)
{
    off64_t offset;

    if (mem_offset64(addr, NOFD, 1, &offset, NULL) == -1) {
        switch (errno) {
        case EACCES:
            ado_error("memPhys: EACCES at 0x%08x", addr);
            break;
        case EBADF:
            ado_error("memPhys: EBADF");
            break;
        case EINVAL:
            ado_error("memPhys: EINVAL");
            break;
        case ENODEV:
            ado_error("memPhys: ENODEV");
            break;
        case ENOSYS:
            ado_error("memPhys: mem_offset64 not supported");
            break;
        default:
            ado_error("memPhys: unsupported mem_offset64 error (errno=%d)", errno);
            break;
        }
        return 0;
    }
    return offset;
}

uint64_t time_stamp_us(void)
{
    static struct qtime_entry *qtime;
    uint64_t adjust;
    uint64_t nsec;

    if (qtime == NULL)
        qtime = SYSPAGE_ENTRY(qtime);
    do {
        nsec = qtime->nsec;
        adjust = qtime->nsec_tod_adjust;
    } while (nsec != qtime->nsec || adjust != qtime->nsec_tod_adjust);
    nsec += adjust;
    return nsec / 1000;
}

const char _QNX_info_deva_ctrl_hbfab[256] =
    "NAME=deva-ctrl-hbfab.so\0"
    "DATE=2006/11/15_12-22-05_UTC\0"
    "HOST=OEKAN17E\0"
    "USER=AHeiner\0"
    "PLABEL=PL_qnx_deva-ctrl-hbfab_06463A\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP10_06462A\0"
    "GCC_VERSION=2.95.3\0"
    "CPU=sh";

static char *get_QNX_info(char *key)
{
    int len;
    const char *p;
    const char *end;

    if (key == NULL) {
        ado_error("get_QNX_info: NULL pointer detected");
    } else {
        len = strlen(key);
        p = _QNX_info_deva_ctrl_hbfab;
        end = p + sizeof(_QNX_info_deva_ctrl_hbfab);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return (char *)p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}

void signalHandler(int sig)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", sig);
    endProcess(0);
}

void endProcess(int status)
{
    hbSlogProcessTerminate();
    exit(status);
}

unsigned char fpga_get_modulrev(hbfab_regs_t *regs, unsigned char idx)
{
    signed char rev;

    if (regs == NULL)
        return 0;
    regs->modrev = idx;
    rev = regs->modrev;
    if (rev < 0) {
        ado_error("HBFAB: error getting FPGA Revision Idx 0x%x returns %d", idx, rev);
        rev = 0;
    }
    return rev;
}

void fpga_show_modulversion(hbfab_regs_t *regs)
{
    unsigned char rev = fpga_get_modulrev(regs, 0);
    unsigned char year = fpga_get_modulrev(regs, 2);
    unsigned char week = fpga_get_modulrev(regs, 4);
    unsigned char sub = fpga_get_modulrev(regs, 5);

    ado_error("HBFAB: FPGA revision %x/20%02x KW%02x rev %x", year, week, sub, rev);
}
