#include "hbfacb.h"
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
#include "hbslog.c"

#ifdef __USAGE
%C - Audio driver for Becker FPGA Audio Capture Port

This is a DLL of the io-audio system.

Options:

    vid=xxxx        PCI verndor ID
    
    did=xxxx        PCI device ID
    
    device=xxx      Name of the module to attach
    
    *** The following option must FOLLOW a device option
    
    int=xxx         Interrupt (default = disable) (must be specified for each module)

    dma=xxx         SH4 PCIDMA Channel (default = disable)
    
    base=xxx        Base address of the FPGA module (must be specified for each module)
    
    mode=xxxxx      Transfer mode to use (dma, copy, bounce) (default = copy)
    
    pages=xxxx      Number of buffer pages in the driver (io-audio) (default=2)
    
    pagesize=xxxxx  The size of the buffer pages in bytes (default = 8192)
                    Please use only values that are at least a multiple of 32
                    (cache line alignment). Better use multiples of 4KB, since
                    the MMU will have to allocate memory pages at this size anyway.
                   
                    The total buffer size in the driver is pages*pagesize.
    
 
    
Example

io-audio -dhbfacb vid=0x10ee,did=0x7050,device=MicIN,base=0x0e0000,int=4,mode=bounce,dma=1
#endif

void *ado_pcm_buf_map(ado_pcm_config_t *config, off64_t phys, size_t size, uint32_t flags);
void ado_pcm_buf_free(ado_pcm_config_t *config);

int cardBaseAddr = -1;
volatile char optWatchdog = 0;
int availChannelCount = 0;
unsigned int vendorId = 0x10ee;
unsigned int deviceId = 0x7007;
unsigned char slogSeverity = _SLOG_INFO;

hbfacb_t *hbfacbChannel[HBFACB_MAX_CHANNELS];
uint32_t optBaseAddr[HBFACB_MAX_CHANNELS];
char optDeviceName[HBFACB_MAX_CHANNELS][HBFACB_DEVICE_NAME_LEN];
uint8_t optMode[HBFACB_MAX_CHANNELS];
uint8_t optNoninterleave[HBFACB_MAX_CHANNELS];
int optDebug[HBFACB_MAX_CHANNELS];
ado_mutex_t intLock;

static char *get_QNX_info(char *key);

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

static snd_mixer_voice_t stereo_voices[2] = { { SND_MIXER_VOICE_LEFT, 0 }, { SND_MIXER_VOICE_RIGHT, 0 } };

char *TRANSFER_MODES[] = { "none", "dma", "copy", "bounce" };

void hbfacb_RxEnable(hbfacb_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfacb_RxEnable: hbfacb_channel was NULL");
        return;
    }
    TraceEvent(HBFACB_TRACE, 0, "AUDIO - hbfacb_RxEnable");
    ch->curPage = 0;
    ch->curFrag = 0;
    ch->bounceFill = 0;
    ch->regs->intmask |= 6;
    ch->regs->ctrl |= 2;
}

void hbfacb_RxDisable(hbfacb_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfacb_RxDisable: hbfacb_channel was NULL");
        return;
    }
    TraceEvent(HBFACB_TRACE, 0, "AUDIO - hbfacb_RxDisable");
    ch->regs->intmask = 0;
    if (ch->dma != -1)
        pciDma_reinit(ch->dmaHandle);
    ch->regs->ctrl &= ~2;
    ch->timestamp = 0;
}

int32_t hbfacb_capabilities(hbfacb_t *ch, HW_CONTEXT_T *hw, snd_pcm_channel_info_t *info)
{
    int avail = 1;

    if (ch == NULL || info == NULL) {
        ado_error("hbfacb_RxDisable: hbfacb_channel was NULL");
        return 0;
    }
    if (info->channel == SND_PCM_CHANNEL_CAPTURE && ch->subchn != NULL)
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
        ado_error("hbfacb_capabilities: error NO_CHANNEL");
    } else {
        info->formats = ch->cap.formats;
        info->rates = ch->cap.rates;
        info->min_rate = ch->cap.min_rate;
        info->max_rate = ch->cap.max_rate;
        info->min_voices = ch->cap.min_voices;
        info->max_voices = ch->cap.max_voices;
        info->max_buffer_size = ch->hostBufSize;
        info->min_fragment_size = 4;
        info->max_fragment_size = (int)ch->hostBufSize / 2;
        info->transfer_block_size = (int)ch->hostBufSize / 2;
        info->fragment_align = 4;
    }
    return 0;
}

int32_t hbfacb_capture_acquire(hbfacb_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T **pc, ado_pcm_config_t *config,
                               ado_pcm_subchn_t *subchn, uint32_t *why_failed)
{
    uint32_t size;
    uint32_t flags = 0;
    int voices;
    int nfrags;
    int fsize;

    if (ch == NULL || hw == NULL || why_failed == NULL || config == NULL) {
        ado_error("hbfacb_capture_acquire: parameter was NULL");
        return 0;
    }
    if (ch->subchn != NULL) {
        *why_failed = SND_PCM_PARAMS_NO_CHANNEL;
        ado_error("HBFACB: SND_PCM_PARAMS_NO_CHANNEL");
        return EAGAIN;
    }
    ch->dropmode = 0;
    if (ch->features & 0x2000) {
        if (config->format.voices != ch->voices >> 1 && config->format.voices != ch->voices) {
            *why_failed = SND_PCM_PARAMS_BAD_VOICES;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_VOICES");
            return EINVAL;
        }
    } else if (ch->mode == HBFACB_MODE_DMA) {
        if (config->format.voices != ch->voices) {
            *why_failed = SND_PCM_PARAMS_BAD_VOICES;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_VOICES - use bounce or copy mode");
            return EINVAL;
        }
    } else {
        if (config->format.voices == 1 && ch->voices == 4) {
            *why_failed = SND_PCM_PARAMS_BAD_MODE;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_MODE - DROPMODE_1of4 not supported");
            return EINVAL;
        }
        if (config->format.voices == 3 && ch->voices == 4) {
            *why_failed = SND_PCM_PARAMS_BAD_MODE;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_MODE - DROPMODE_3of4 not supported");
            return EINVAL;
        }
        if (config->format.voices == 1 && ch->voices == 2) {
            *why_failed = SND_PCM_PARAMS_BAD_MODE;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_MODE - DROPMODE_1of2 not supported");
            return EINVAL;
        }
        if (config->format.voices == 2 && ch->voices == 4)
            ch->dropmode = 1;
    }
    ch->regs->ctrl |= 1;
    if (config->mode.block.frags_max <= 0)
        nfrags = 1;
    else
        nfrags = config->mode.block.frags_max;
    fsize = config->mode.block.frag_size;
    if (fsize <= 0) {
        fsize = ch->hostPageSize;
        nfrags = 1;
    }
    size = fsize * nfrags;
    if (size > ch->hostBufSize / ch->hostPageCount) {
        ch->regs->ctrl &= ~1;
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFACB: requested fragsize to large=%d (hostPageSize=%d)", size, ch->hostBufSize / ch->hostPageCount);
        return EINVAL;
    }
    if (size > ch->fpgaPageSize) {
        ch->hostFragCount = size / ch->fpgaPageSize + (size % ch->fpgaPageSize != 0);
        ch->hostFragSize = size / ch->hostFragCount;
    } else {
        ch->hostFragCount = 1;
        ch->hostFragSize = size;
    }
    if (size % ch->hostFragCount != 0) {
        ch->regs->ctrl &= ~1;
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFACB: hostBuffer size=%d is not dividable by %d", size, ch->hostFragCount);
        return EINVAL;
    }
    if (size < 16) {
        ch->regs->ctrl &= ~1;
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFACB: hostBuffer size=%d is to small (min = %d)", size, 16);
        return EINVAL;
    }
    voices = config->format.voices * 2;
    if (ch->hostFragSize % voices != 0) {
        ch->regs->ctrl &= ~1;
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_error("HBFACB: hostBuffer size=%d is not alligned to %d (%d voices of %d bytes)", ch->hostFragSize,
                  config->format.voices * 2, config->format.voices, 2);
        return EINVAL;
    }
    config->mode.block.frag_size = ch->hostFragSize * ch->hostFragCount;
    config->mode.block.frags_max = ch->hostPageCount > 1 ? ch->hostPageCount - 1 : 1;
    config->mode.block.frags_min = config->mode.block.frags_max;
    config->mode.block.frags_total = config->mode.block.frags_max + 1;
    ch->hostPageSize = config->mode.block.frag_size;
    if (ch->mode == HBFACB_MODE_BOUNCE) {
        ch->bounceFrag = ch->hostFragSize;
        ch->bounceAlign = ch->bounceFrag & 31 ? ch->bounceFrag / 32 * 32 + 32 : ch->bounceFrag;
        if (ch->dropmode == 1)
            ch->bounceCount = ch->hostFragCount * 2;
        else
            ch->bounceCount = ch->hostFragCount;
        HBFACB_DEBUG(DB_LVL_DRIVER, "HBFACB: bounceBuffer=%d alligned to %d cnt=%d hfrags=%d", ch->bounceFrag,
                     ch->bounceAlign, ch->bounceCount, ch->hostFragSize);
    } else if (ch->dropmode == 1 || ch->dropmode == 2) {
        if (ch->hostFragSize * 2 <= ch->fpgaPageSize) {
            HBFACB_DEBUG(DB_LVL_DRIVER, "HBFACB: DROPMODE doubling FragSize and PageSize");
            ch->hostFragSize *= 2;
        } else {
            HBFACB_DEBUG(DB_LVL_DRIVER, "HBFACB: DROPMODE doubling FragCount");
            ch->hostFragCount *= 2;
        }
    }
    ch->regs->level = (ch->hostFragSize >> 2) - 1;
    ch->reqVoices = config->format.voices;
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: buffersize = %d", ch->regs->level);
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: set values fmt=0x%x rate=%d vo=%d spec=0x%08x interl=0x%x",
                 config->format.format, config->format.rate, config->format.voices, config->format.special,
                 config->format.interleave);
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: config->block frag_size=%d frags_max=%d frags_min=%d frags_total=%d",
                 config->mode.block.frag_size, config->mode.block.frags_max, config->mode.block.frags_min,
                 config->mode.block.frags_total);
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: hostFragCount=%d hostFragSize=%d hostPageCount=%d hostPageSize=%d",
                 ch->hostFragCount, ch->hostFragSize, ch->hostPageCount, ch->hostPageSize);
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: ================================================================");
    if (!(ch->features & 0x2000)) {
        if (config->format.rate > ch->rate) {
            *why_failed = SND_PCM_PARAMS_BAD_RATE;
            ado_error("HBFACB: Error=>SND_PCM_PARAMS_BAD_RATE");
            ch->regs->ctrl &= ~1;
            return EINVAL;
        }
        switch (ch->rate / config->format.rate) {
        case 1:
            ch->regs->ctrl = ch->regs->ctrl;
            break;
        case 2:
            ch->regs->ctrl |= 0x40;
            break;
        case 4:
            ch->regs->ctrl |= 0xc0;
            break;
        default:
            *why_failed = SND_PCM_PARAMS_BAD_RATE;
            ado_error("HBFACB: SND_PCM_PARAMS_BAD_RATE");
            ch->regs->ctrl &= ~1;
            return EINVAL;
        }
    }
    flags = ch->mode == HBFACB_MODE_DMA ? 0x100000 | ADO_SHM_DMA_SAFE : 0x300000;
    ado_pcm_buf_map(config, ch->hostPhys, ch->hostPageSize * ch->hostPageCount, flags);
    ch->hostVirt = config->dmabuf.addr;
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: dmabuf: p=0x%08llx v=0x%08x Host: p=0x%08x (%d) flags=0x%x",
                 config->dmabuf.phys_addr, ch->hostVirt, ch->hostPhys, ch->hostPageSize * ch->hostPageCount,
                 flags);
    HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: bounce: phys=0x%08x virt=0x%08x (%d)", ch->bouncePhys, ch->bounceVirt,
                 ch->bounceSize);
    if ((config->dmabuf.size & 0xfff) == 0 && ch->hostPageSize * ch->hostPageCount > config->dmabuf.size) {
        ado_error("HBFACB: dmabuf size=%d to small (requested=%d)", config->dmabuf.size,
                  ch->hostPageSize * ch->hostPageCount);
        ch->regs->ctrl &= ~1;
        *why_failed = SND_PCM_PARAMS_BAD_MODE;
        ado_pcm_buf_free(config);
        return EINVAL;
    }
    memset(config->dmabuf.addr, 0, ch->hostPageSize * ch->hostPageCount);
    ch->subchn = subchn;
    ch->totalBytes = 0;
    return EOK;
}

int hbfacb_reset(hbfacb_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfacb_reset: hbfacb_channel is NULL");
        return 0;
    }
    TraceEvent(HBFACB_TRACE, 0, "hbfacb_reset called");
    ch->regs->ctrl = 0;
    ch->regs->intmask = 0;
    ch->regs->intstatus = 0xffff;
    return 0;
}

int32_t hbfacb_capture_release(hbfacb_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    if (ch == NULL) {
        ado_error("hbfacb_capture_release: hbfacb_channel was NULL");
        return 0;
    }
    hbfacb_reset(ch);
    ado_pcm_buf_free(config);
    ch->subchn = NULL;
    return 0;
}

int32_t hbfacb_prepare(hbfacb_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    if (ch == NULL) {
        ado_error("hbfacb_prepare: hbfacb_channel was NULL");
        return 0;
    }
    ch->bounceIdx = 0;
    ch->curPage = 0;
    ch->curFrag = 0;
    ch->position = 0;
    ch->timestamp = 0;
    ch->bounceFill = 0;
    ch->overrun = 0;
    return 0;
}

int32_t hbfacb_reconstitute(hbfacb_t *ch, ado_pcm_config_t *config, int8_t *dmaptr, size_t size)
{
    uint32_t *src;
    uint32_t i;
    int n;
    uint32_t total;
    int skip;
    uint32_t delay;

    if (ch == NULL || config == NULL || dmaptr == NULL) {
        ado_error("hbfacb_reconstitute: NULL pointer detected");
        return 1;
    }
    TraceEvent(HBFACB_TRACE, ch->totalBytes, "hbfacb_reconstitute called");
    if (ch->overrun == 1) {
        ado_error("HBFACB: Buffer overrun in FPGA. data has been lost!");
        ch->overrun = 0;
    }
    if (ch->mode == HBFACB_MODE_COPY)
        return 0;
    delay = 8;
    do {
        if (pciDma_status(ch->dmaHandle) != 0)
            break;
        nanospin_ns(delay * 1000);
        delay *= 2;
    } while (delay < 500);
    if (ch->mode == HBFACB_MODE_BOUNCE) {
        n = 0;
        if (ch->bounceFill > 1)
            ado_error("HBFACB: Bounce buffer overflow. Audio data has been lost!");
        src = (uint32_t *)ch->bounceVirt;
        total = ch->bounceFrag * ch->bounceCount;
        skip = ch->bounceAlign - ch->bounceFrag;
        switch (ch->dropmode) {
        case 0:
            for (i = 0; i < total; i += 4) {
                n += 4;
                *(uint32_t *)dmaptr = *src;
                if (n >= ch->bounceFrag) {
                    src = (uint32_t *)((uint8_t *)src + skip);
                    n = 0;
                }
                src++;
                dmaptr += 4;
            }
            break;
        case 1:
            for (i = 0; i < total; i += 8) {
                n += 8;
                *(uint32_t *)dmaptr = *src;
                if (n >= ch->bounceFrag) {
                    src = (uint32_t *)((uint8_t *)src + skip);
                    n = 0;
                }
                src += 2;
                dmaptr += 4;
            }
            break;
        default:
            ado_error("hbfacb_reconstitute: unknown dropmode detected");
            break;
        }
        ch->bounceFill = 0;
    }
    return 0;
}

int32_t hbfacb_trigger(hbfacb_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, uint32_t cmd)
{
    if (cmd == ADO_PCM_TRIGGER_GO) {
        TraceEvent(HBFACB_TRACE, 1, "hbfacb_trigger GO");
        hbfacb_RxEnable(ch);
    } else {
        TraceEvent(HBFACB_TRACE, 1, "hbfacb_trigger STOP or other");
        hbfacb_RxDisable(ch);
    }
    return 0;
}

uint32_t hbfacb_position(hbfacb_t *ch, HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config)
{
    if (ch == NULL) {
        ado_error("hbfacb_position: hbfacb_channel was NULL");
        return 0;
    }
    return ch->position;
}

#define HBFACB_CHANNEL_FUNCS(n) \
    void hbfacb_RxEnable_##n(void) \
    { \
        hbfacb_RxEnable(hbfacbChannel[n]); \
    } \
    void hbfacb_RxDisable_##n(void) \
    { \
        hbfacb_RxDisable(hbfacbChannel[n]); \
    } \
    int32_t hbfacb_capabilities_##n(HW_CONTEXT_T *hw, snd_pcm_channel_info_t *info) \
    { \
        return hbfacb_capabilities(hbfacbChannel[n], hw, info); \
    } \
    int32_t hbfacb_capture_acquire_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T **pc, ado_pcm_config_t *config, \
                                       ado_pcm_subchn_t *subchn, uint32_t *why_failed) \
    { \
        return hbfacb_capture_acquire(hbfacbChannel[n], hw, pc, config, subchn, why_failed); \
    } \
    int32_t hbfacb_capture_release_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfacb_capture_release(hbfacbChannel[n], hw, pc, config); \
    } \
    int32_t hbfacb_prepare_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfacb_prepare(hbfacbChannel[n], hw, pc, config); \
    } \
    int32_t hbfacb_trigger_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, uint32_t cmd) \
    { \
        return hbfacb_trigger(hbfacbChannel[n], hw, pc, cmd); \
    } \
    uint32_t hbfacb_position_##n(HW_CONTEXT_T *hw, PCM_SUBCHN_CONTEXT_T *pc, ado_pcm_config_t *config) \
    { \
        return hbfacb_position(hbfacbChannel[n], hw, pc, config); \
    } \
    int32_t hbfacb_reconstitute_##n(ado_pcm_config_t *config, int8_t *dmaptr, size_t size) \
    { \
        return hbfacb_reconstitute(hbfacbChannel[n], config, dmaptr, size); \
    }

HBFACB_CHANNEL_FUNCS(0)
HBFACB_CHANNEL_FUNCS(1)
HBFACB_CHANNEL_FUNCS(2)
HBFACB_CHANNEL_FUNCS(3)
HBFACB_CHANNEL_FUNCS(4)

#define HBFACB_CAPTURE_FUNCS(n) \
    { hbfacb_capabilities_##n, hbfacb_capture_acquire_##n, hbfacb_capture_release_##n, hbfacb_prepare_##n, \
      hbfacb_trigger_##n, hbfacb_position_##n, hbfacb_reconstitute_##n }

ado_pcm_hw_t capture_funcs_cnl[HBFACB_MAX_CHANNELS] = {
    HBFACB_CAPTURE_FUNCS(0), HBFACB_CAPTURE_FUNCS(1), HBFACB_CAPTURE_FUNCS(2), HBFACB_CAPTURE_FUNCS(3),
    HBFACB_CAPTURE_FUNCS(4),
};

const char _QNX_info_deva_ctrl_hbfacb[256] =
    "NAME=deva-ctrl-hbfacb.so\0"
    "DATE=2007/05/04_09-40-04_UTC\0"
    "HOST=LAP_SBEHNSEN\0"
    "USER=sbehnsen\0"
    "PLABEL=PL_qnx_deva-ctrl-hbfacb_07185A\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP10_07142A\0"
    "GCC_VERSION=3.4.4\0"
    "CPU=sh";

static char *get_QNX_info(char *key)
{
    int len;
    const char *p;
    const char *end;

    len = strlen(key);
    p = _QNX_info_deva_ctrl_hbfacb;
    end = p + sizeof(_QNX_info_deva_ctrl_hbfacb);
    while (p < end && *p) {
        if (!strncmp(p, key, len) && p[len] == '=')
            return (char *)p + len + 1;
        p += strlen(p) + 1;
    }
    return "?";
}

int32_t ctrl_destroy(HW_CONTEXT_T *hw)
{
    int i;

    ado_error("HBFACB: driver terminated");
    pthread_mutex_destroy(&hw->lock);
    free(hw);
    for (i = 0; i < availChannelCount; i++)
        free(hbfacbChannel[i]);
    for (i = 0; i < availChannelCount; i++) {
        if (hbfacbChannel[i]->dma != -1) {
            pciDma_fini();
            break;
        }
    }
    return 0;
}

void readData(hbfacb_t *ch)
{
    volatile uint32_t *src;
    uint32_t *dst;
    uint32_t n;
    volatile uint32_t dummy;

    if (ch == NULL) {
        ado_error("readData: pChannel was NULL");
        return;
    }
    src = (volatile uint32_t *)ch->base;
    TraceEvent(HBFACB_TRACE, ch->hostFragSize, "hbfacb: readData start");
    if (ch->dropmode == 1) {

        dst = (uint32_t *)(ch->hostVirt + ch->curPage * ch->hostPageSize + ch->curFrag * (ch->hostFragSize >> 1));
        for (n = ch->hostFragSize >> 3; n != 0; n--) {
            *dst++ = *src;
            dummy = *src;
        }
        ch->totalBytes += ch->hostFragSize >> 1;
        ch->position += ch->hostFragSize >> 1;
    } else {

        dst = (uint32_t *)(ch->hostVirt + ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize);
        for (n = ch->hostFragSize >> 2; n != 0; n--)
            *dst++ = *src++;
        ch->totalBytes += ch->hostFragSize;
        ch->position += ch->hostFragSize;
    }
    if (++ch->curFrag == ch->hostFragCount) {
        ch->curFrag = 0;
        ch->curPage++;
        dma_interrupt(ch->subchn);
        ch->position = 0;
        if (ch->curPage == ch->hostPageCount) {
            ch->curPage = 0;
            ch->position = 0;
        }
    }
    TraceEvent(HBFACB_TRACE, 0, "hbfacb: readData done");
}

int reloadDMAEngine(hbfacb_t *ch)
{
    uint32_t addr;
    uint32_t step;
    uint8_t *p;
    int i;
    uint32_t dst;
    uint32_t len;
    uint32_t pos;
    uint32_t idx;
    int present = 0;

    if (ch == NULL) {
        ado_error("reloadDMAEngine: pChannel was NULL");
        return 1;
    }
    if (pciDma_await(ch->dmaHandle, 1) == ETIMEDOUT) {
        ado_error("HBFACB: DMA engine is not becomming ready 1");
        TraceEvent(HBFACB_TRACE, 0, "HBFACB: DMA engine is not becomming ready 1");
        pciDma_reinit(ch->dmaHandle);
        return 1;
    }
    if (pciDma_status(ch->dmaHandle) == -1) {
        ado_error("HBFACB: DMA engine error");
        TraceEvent(HBFACB_TRACE, 0, "HBFACB: DMA engine error");
        pciDma_dumpState(ch->dmaHandle, "HBFACB: DMA engine error");
        return 1;
    }
    if (ch->mode == HBFACB_MODE_DMA) {
        addr = ch->curPage * ch->hostPageSize + ch->curFrag * ch->hostFragSize + ch->hostPhys;
        len = ch->hostFragSize;
    } else if (ch->mode == HBFACB_MODE_BOUNCE) {
        addr = ch->bouncePhys + ch->bounceIdx * ch->bounceAlign;
        p = ch->bounceVirt + ch->bounceIdx * ch->bounceAlign;
        len = ch->bounceFrag;
        for (i = ch->bounceAlign / 32; i != 0; i--) {
            __asm__ __volatile__("ocbi @%0" : : "r"(p));
            p += 32;
        }
    } else {
        ado_error("HBFACB: reloadDMAEngine with unsupported transfer mode (%d) called", ch->mode);
        return 1;
    }
    dst = ch->dmaAddr;
    if (ch->present == 1)
        present = 1;
    TraceEvent(HBFACB_TRACE, len, "hbfacb: DMA start");
    pciDma_start(ch->dmaHandle, present, addr, dst, len, 0);
    if (ch->dropmode == 1) {
        step = ch->hostFragSize >> 1;
        ch->totalBytes += step;
    } else {
        ch->totalBytes += ch->hostFragSize;
        step = ch->hostFragSize;
    }
    pos = ch->position + step;
    if (ch->mode == HBFACB_MODE_DMA) {
        ch->position = pos;
        if (++ch->curFrag == ch->hostFragCount) {
            ch->curFrag = 0;
            ch->curPage++;
            dma_interrupt(ch->subchn);
            if (ch->curPage == ch->hostPageCount) {
                ch->curPage = 0;
                ch->position = 0;
            }
        }
    } else if ((idx = ch->bounceIdx + 1) == ch->bounceCount) {
        if (ch->bounceFill == 1) {
            ch->position = pos;
            ch->bounceIdx = idx;
            TraceEvent(HBFACB_TRACE, 0, "HBFACB: Bounce Buffer overflow!");
        }
        ch->bounceIdx = 0;
        ch->position = 0;
        dma_interrupt(ch->subchn);
        ch->bounceFill++;
    } else {
        ch->bounceIdx = idx;
        ch->position = pos;
    }
    return 0;
}

void hbfacb_interrupt(HW_CONTEXT_T *hw, int32_t irq)
{
    int i;
    uint8_t status;

    pthread_mutex_lock(&intLock);
    for (i = 0; i < availChannelCount; i++) {
        status = hbfacbChannel[i]->regs->intstatus;
        if (status == 0)
            continue;
        TraceEvent(HBFACB_TRACE, status, "hbfacb_interrupt");
        if (status & 4) {
            hbfacbChannel[i]->overrun = 1;
            TraceEvent(HBFACB_TRACE, i, "hbfacb_interrupt: buffer overrun (resetting FACB port)");
            pciDma_reinit(hbfacbChannel[i]->dmaHandle);
            hbfacbChannel[i]->regs->ctrl &= ~2;
            hbfacbChannel[i]->regs->ctrl |= 2;
            hbfacbChannel[i]->regs->intstatus = status;
            continue;
        }
        if (!(status & 2))
            continue;
        hbfacbChannel[i]->regs->intstatus = status;
        switch (hbfacbChannel[i]->mode) {
        case HBFACB_MODE_COPY:
            readData(hbfacbChannel[i]);
            break;
        case HBFACB_MODE_DMA:
        case HBFACB_MODE_BOUNCE:
            reloadDMAEngine(hbfacbChannel[i]);
            break;
        default:
            ado_error("hbfacb_interrupt: unknown transfer mode %d", hbfacbChannel[i]->mode);
            break;
        }
    }
    pthread_mutex_unlock(&intLock);
}

int hwAttach(unsigned int vendor, unsigned int device)
{
    if (fpgaAttach(vendor, device) == 0)
        return 1;
    ado_error("HBFACB: Problem attaching to PCI card at 0x%x vid=0x%x did=0x%x", vendor, device, cardBaseAddr);
    return 0;
}

void *mapDeviceWindow(int offset, uint32_t size)
{
    if (*pci_info.BaseAddressSize != 0)
        return mmap_device_memory(0, size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED | MAP_PHYS,
                                  pci_info.CpuBaseAddress[0] + offset);
    ado_error("Unable to MAP FPGA at 0x%08x + 0x%08x size 0x%08x", pci_info.CpuBaseAddress[0], offset, size);
    exit(0);
}

int32_t hbfacb_mixer_reset(MIXER_CONTEXT_T *hw)
{
    printf(" HBFACB: hbfacb_mixer_reset called!\n");
    return 0;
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

void *hbfacb_watchdog(void *arg)
{
    uint64_t now;
    int i;

    for (;;) {
        now = time_stamp_us();
        for (i = 0; i < availChannelCount; i++) {
            if (hbfacbChannel[i]->timestamp != 0 && hbfacbChannel[i]->timestamp + 250000 < now) {
                system("slay ktrace");
                ado_error("HBFACB: Watchdog triggered on channel %d", i);
                ado_error("HBFACB: -> status    = 0x%08x", hbfacbChannel[i]->regs->status);
                ado_error("HBFACB: -> intstatus = 0x%08x", *(volatile uint8_t *)&hbfacbChannel[i]->regs->intstatus);
                ado_error("HBFACB: -> dmastatus = 0x%08x", pciDma_status(hbfacbChannel[i]->dmaHandle));
                hbfacbChannel[i]->timestamp = 0;
            }
        }
        delay(250);
    }
}

void ctrl_version(int *major, int *minor)
{
    if (major == NULL) {
        ado_error("HBFACB: ctrl_version - MyMajor pointer detected");
    } else if (minor == NULL) {
        ado_error("HBFACB: ctrl_version - MyMinor NULL pointer detected");
    } else {
        *major = 4;
        *minor = 1;
    }
}

uint32_t memPhys(void *addr)
{
    off64_t offset;

    if (mem_offset64(addr, NOFD, 1, &offset, NULL) == -1)
        return -1;
    return offset;
}

int hbfacb_init_channel(hbfacb_t *ch)
{
    if (ch == NULL) {
        ado_error("hbfacb_init_channel: hbfacb_channel was NULL");
        return -1;
    }
    switch (ch->mode) {
    case HBFACB_MODE_BOUNCE:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->bounceSize = ch->hostBufSize / ch->hostPageCount * 4;
        ch->bounceVirt = mmap(NULL, ch->bounceSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->hostPhys = memPhys(ch->hostVirt);
        ch->bouncePhys = memPhys(ch->bounceVirt);
        break;
    case HBFACB_MODE_COPY:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        ch->hostPhys = memPhys(ch->hostVirt);
        break;
    case HBFACB_MODE_DMA:
        ch->hostVirt = mmap(NULL, ch->hostBufSize, PROT_READ | PROT_WRITE, MAP_PHYS | MAP_ANON, NOFD, 0);
        mem_offset(ch->hostVirt, NOFD, 1, (off_t *)&ch->hostPhys, NULL);
        break;
    }
    ch->cap.max_fragsize = ch->hostBufSize;
    ch->cap.max_dma_size = ch->hostBufSize;
    return 0;
}

static int32_t build_hbfacb_nav_mixer(HW_CONTEXT_T *hw, ado_mixer_t *mixer)
{
    int error = 0;
    int32_t pcm_devs = 0;
    ado_mixer_delement_t *pcm;
    ado_mixer_delement_t *input;

    if (hw == NULL || mixer == NULL) {
        ado_error("build_hbfacb_nav_mixer: null pointer detected");
        return -1;
    }
    if (!error && (pcm = ado_mixer_element_pcm1(mixer, "Control", SND_MIXER_ETYPE_CAPTURE1, 1, &pcm_devs)) == NULL)
        error++;
    if (!error && (input = ado_mixer_element_io(mixer, "Input", SND_MIXER_ETYPE_INPUT, 0, 2, stereo_voices)) == NULL)
        error++;
    if (!error && ado_mixer_element_route_add(mixer, input, pcm) != 0)
        error++;
    if (!error && (hw->group = ado_mixer_capture_group_create(hw->mixer, "Control", SND_MIXER_CHN_MASK_STEREO, hw->vol,
                                                               hw->mute, NULL, NULL)) == NULL)
        error++;
    if (!error)
        return 0;
    return -1;
}

static int32_t hbfacb_nav_mixer(ado_card_t *card, HW_CONTEXT_T *hw)
{
    int i;

    if (card == NULL || hw == NULL) {
        ado_error("hbfacb_nav_mixer: NULL pointer detected");
        return -1;
    }
    if (ado_mixer_create(card, "Audio input to HBFACB", &hw->mixer, hw) != 0)
        return -1;
    if (build_hbfacb_nav_mixer(hw, hw->mixer) != 0)
        return -1;
    for (i = 0; i < availChannelCount; i++)
        hbfacb_reset(hbfacbChannel[i]);
    ado_mixer_set_reset_func(hw->mixer, hbfacb_mixer_reset);
    return 0;
}

int32_t ctrl_init(HW_CONTEXT_T **hw_context, ado_card_t *card, char *args)
{
    uint8_t dma[HBFACB_MAX_CHANNELS];
    int irq[HBFACB_MAX_CHANNELS];
    int irqUsed[HBFACB_MAX_CHANNELS];
    int pagesize[HBFACB_MAX_CHANNELS];
    int pages[HBFACB_MAX_CHANNELS];
    char *value;
    HW_CONTEXT_T *hw;
    int dmaAllocated;
    pcidma_chan_t *dmaHandle = NULL;
    const pcidma_module_info_t *moduleInfo;
    int i, j, err;
    int used;
    int n;
    static char *opts[] = { "vid", "did", "device", "int", "dma", "base", "noninterleave", "mode", "pagesize",
                            "watchdog", "debug", "pages", NULL };

    hbSlogProcessStart();
    hb_slogf_info("Label: %s QNX: %s Built: %s", get_QNX_info("PLABEL"), get_QNX_info("QNX_LABEL"),
                  get_QNX_info("DATE"));
    if (card == NULL || hw_context == NULL || args == NULL) {
        ado_error("HBFACB: ctrl_init: NULL pointer detected");
        return -1;
    }
    for (i = 0; signals[i]; i++) {
        if (signal(signals[i], signalHandler) == SIG_ERR)
            hb_slogf_error("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno,
                           strerror(errno));
    }
    ado_error("HBFACB: Driver starting (%s %s)", "May  4 2007", "11:39:56");
    for (i = 0; i < HBFACB_MAX_CHANNELS; i++) {
        hbfacbChannel[i] = NULL;
        optBaseAddr[i] = 0;
        optDeviceName[i][0] = 0;
        optMode[i] = HBFACB_MODE_COPY;
        dma[i] = -1;
        irq[i] = -1;
        irqUsed[i] = -1;
        optNoninterleave[i] = 0;
        pages[i] = 2;
        pagesize[i] = 0x2000;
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
            if (availChannelCount < HBFACB_MAX_CHANNELS) {
                if (strlen(value) > HBFACB_DEVICE_NAME_LEN - 1)
                    ado_error("HBFACB: Device name (%s) to long, it will be truncated", value);
                strncpy(optDeviceName[availChannelCount], value, HBFACB_DEVICE_NAME_LEN - 1);
                optDeviceName[availChannelCount][HBFACB_DEVICE_NAME_LEN - 1] = 0;
                availChannelCount++;
            } else {
                ado_error("HBFACB: Ignoring device=%s (max channels = %d)", value, HBFACB_MAX_CHANNELS);
            }
            break;
        case 3:
            if (availChannelCount == 0) {
                ado_error("HBFACB: int option (%s) without previous device option found", value);
                break;
            }
            irq[availChannelCount - 1] = (uint16_t)strtol(value, NULL, 0);
            break;
        case 4:
            if (availChannelCount == 0) {
                ado_error("HBFACB: dma option (%s) without previous device option found", value);
                break;
            }
            dma[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 5:
            if (availChannelCount == 0) {
                ado_error("HBFACB: base option (%s) without previous device option found", value);
                break;
            }
            optBaseAddr[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 6:
            if (availChannelCount == 0) {
                ado_error("HBFACB: noninterleave option (%s) without previous device option found", value);
                break;
            }
            optNoninterleave[availChannelCount - 1] = 1;
            break;
        case 7:
            if (availChannelCount == 0) {
                ado_error("HBFACB: mode option (%s) without previous device option found", value);
                break;
            }
            if (strncmp(value, "dma", 3) == 0)
                optMode[availChannelCount - 1] = HBFACB_MODE_DMA;
            else if (strncmp(value, "copy", 4) == 0)
                optMode[availChannelCount - 1] = HBFACB_MODE_COPY;
            else if (strncmp(value, "bounce", 3) == 0)
                optMode[availChannelCount - 1] = HBFACB_MODE_BOUNCE;
            break;
        case 8:
            if (availChannelCount == 0) {
                ado_error("HBFACB: page size option (%s) without previous device option found", value);
                break;
            }
            pagesize[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 9:
            optWatchdog = 1;
            break;
        case 10:
            if (availChannelCount == 0) {
                ado_error("HBFACB: debug option (%s) without previous device option found", value);
                break;
            }
            optDebug[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        case 11:
            if (availChannelCount == 0) {
                ado_error("HBFACB: pages option (%s) without previous device option found", value);
                break;
            }
            pages[availChannelCount - 1] = strtol(value, NULL, 0);
            break;
        }
    }
    if (availChannelCount == 0) {
        ado_error("HBFACB: No channels specified, use device options");
        return -1;
    }

    if ((hw = calloc(1, sizeof(HW_CONTEXT_T))) == NULL) {
        ado_error("HBFACB: Unable to allocate memory for hbfacb (%s)", strerror(errno));
        return -1;
    }
    for (i = 0; i < availChannelCount; i++) {
        if ((hbfacbChannel[i] = calloc(1, sizeof(hbfacb_t))) == NULL) {
            ado_error("HBFACB: Unable to allocate memory for hbfacb number %d (%s)", i, strerror(errno));
            free(hw);
            return -1;
        }
    }
    *hw_context = hw;

    if (hwAttach(vendorId, deviceId) == 0) {
        ado_error("HBFACB: Unable to detect PCI device (%s)\n", strerror(errno));
        free(hw);
        for (i = 0; i < availChannelCount; i++)
            free(hbfacbChannel[i]);
        return -1;
    }
    ado_card_set_shortname(card, "hbfacb");
    ado_card_set_longname(card, "harman becker fpga audio capture buffer", 0);

    if (pciDma_init(7, 4))
        ado_error("HBFACB: unnable to attach to DMA controller");
    ado_mutex_init(&hw->lock);

    for (i = 0; i < availChannelCount; i++) {
        hbfacbChannel[i]->regs = mapDeviceWindow(optBaseAddr[i], 0x10000);
        hbfacbChannel[i]->base = (char *)hbfacbChannel[i]->regs + 0x8000;
        hbfacbChannel[i]->features = hbfacbChannel[i]->regs->features;
        hbfacbChannel[i]->fpgaPageSize = 1 << ((hbfacbChannel[i]->features & 0xf) + 1);
        hbfacbChannel[i]->present = 2;
        hbfacbChannel[i]->mode = optMode[i];
        hbfacbChannel[i]->irq = irq[i];
        hbfacbChannel[i]->dma = dma[i];
        hbfacbChannel[i]->hostFragCount =
            pagesize[i] > hbfacbChannel[i]->fpgaPageSize ? pagesize[i] / hbfacbChannel[i]->fpgaPageSize : 1;
        hbfacbChannel[i]->hostPageSize = hbfacbChannel[i]->hostFragCount * hbfacbChannel[i]->fpgaPageSize;
        hbfacbChannel[i]->hostPageCount = pages[i];
        hbfacbChannel[i]->hostBufSize = hbfacbChannel[i]->hostPageSize * hbfacbChannel[i]->hostPageCount;
        hbfacbChannel[i]->noninterleave = optNoninterleave[i];
        HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: Port %s fpgaPageSize=%d hostPageSize=%d hostPageCount=%d hostBufSize=%d",
                     optDeviceName[i], hbfacbChannel[i]->fpgaPageSize, hbfacbChannel[i]->hostPageSize,
                     hbfacbChannel[i]->hostPageCount, hbfacbChannel[i]->hostBufSize);
        hbfacb_reset(hbfacbChannel[i]);
        if (hbfacbChannel[i]->features & 0x1000)
            hbfacbChannel[i]->voices = ((hbfacbChannel[i]->features >> 8) & 7) * 2 + 2;
        else
            hbfacbChannel[i]->voices = ((hbfacbChannel[i]->features >> 8) & 7) + 1;
        hbfacbChannel[i]->stereo = (hbfacbChannel[i]->features & 0x20) >> 5;
        hbfacbChannel[i]->_pad70 = 2;
        switch (hbfacbChannel[i]->features & 0xc0) {
        case 0x80:
            hbfacbChannel[i]->rate = 11025;
            break;
        case 0x40:
            hbfacbChannel[i]->rate = 22050;
            break;
        case 0x00:
            hbfacbChannel[i]->rate = 44100;
            break;
        default:
            hbfacbChannel[i]->rate = -1;
            break;
        }
        hbfacbChannel[i]->cap.max_voices = hbfacbChannel[i]->voices;
        hbfacbChannel[i]->cap.min_voices = 1;
        hbfacbChannel[i]->cap.chn_flags =
            SND_PCM_CHNINFO_BLOCK | SND_PCM_CHNINFO_STREAM | SND_PCM_CHNINFO_BLOCK_TRANSFER;
        hbfacbChannel[i]->cap.chn_flags |=
            optNoninterleave[i] ? SND_PCM_CHNINFO_NONINTERLEAVE : SND_PCM_CHNINFO_INTERLEAVE;
        hbfacbChannel[i]->cap.formats = SND_PCM_FMT_S16_LE | SND_PCM_FMT_SPECIAL;
        hbfacbChannel[i]->cap.rates = SND_PCM_RATE_CONTINUOUS;
        hbfacbChannel[i]->cap.min_rate = 11025;
        hbfacbChannel[i]->cap.max_rate = 44100;
        hbfacbChannel[i]->cap.min_fragsize = 4;
        hbfacbChannel[i]->cap.max_fragsize = hbfacbChannel[i]->hostPageSize;
        hbfacbChannel[i]->cap.max_dma_size = hbfacbChannel[i]->hostPageSize;
        hbfacbChannel[i]->cap.max_frags = 0;
        HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: === Channel %d (%s) configuration ===", i, optDeviceName[i]);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.formats      = 0x%x", hbfacbChannel[i]->cap.formats);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.rates        = 0x%x", hbfacbChannel[i]->cap.rates);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.min_rate     = %d", hbfacbChannel[i]->cap.min_rate);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.max_rate     = %d", hbfacbChannel[i]->cap.max_rate);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.min_voices   = %d", hbfacbChannel[i]->cap.min_voices);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.max_voices   = %d", hbfacbChannel[i]->cap.max_voices);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.min_fragsize = %d", hbfacbChannel[i]->cap.min_fragsize);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.max_fragsize = %d", hbfacbChannel[i]->cap.max_fragsize);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.max_dma_size = %d", hbfacbChannel[i]->cap.max_dma_size);
        HBFACB_DEBUG(DB_LVL_PCM, "       capabilities.max_frags    = %d", hbfacbChannel[i]->cap.max_frags);
        HBFACB_DEBUG(DB_LVL_PCM, "       Channel dma transfer size = 0x%08x", hbfacbChannel[i]->fpgaPageSize);
        HBFACB_DEBUG(DB_LVL_PCM, "       Channel Feature Register  = 0x%04x", hbfacbChannel[i]->features);
        HBFACB_DEBUG(DB_LVL_PCM, "       Channel Rate              = %d", hbfacbChannel[i]->rate);
    }

    for (i = 0; i < availChannelCount; i++)
        hbfacb_init_channel(hbfacbChannel[i]);

    for (i = 0; i < availChannelCount; i++) {
        if (hbfacbChannel[i]->irq == -1)
            continue;
        used = 0;
        for (j = 0; j < availChannelCount; j++) {
            if (irqUsed[j] == hbfacbChannel[i]->irq) {
                used = 1;
                break;
            }
        }
        if (used)
            continue;
        irqUsed[i] = hbfacbChannel[i]->irq;
        if (ado_attach_interrupt(card, hbfacbChannel[i]->irq, hbfacb_interrupt, hw) != 0) {
            ado_error("HBFACB: Unable to attach interrupt %d (%s)...Terminating driver", hbfacbChannel[i]->irq,
                      strerror(errno));
            free(hw);
            for (i = 0; i < availChannelCount; i++) {
                pthread_mutex_destroy(&hbfacbChannel[i]->hw_lock);
                free(hbfacbChannel[i]);
            }
            return -1;
        }
    }

    moduleInfo = pciDma_moduleInfo();
    for (n = 0; n < moduleInfo->hw[0]->nchan; n++) {
        dmaAllocated = 0;
        for (i = 0; i < availChannelCount; i++) {
            if (hbfacbChannel[i]->dma > moduleInfo->hw[0]->nchan) {
                ado_error("HBFACB: DMA Engine does not support channel number %d (max=%d)", hbfacbChannel[i]->dma,
                          moduleInfo->hw[0]->nchan);
                pciDma_fini();
                free(hw);
                for (i = 0; i < availChannelCount; i++) {
                    pthread_mutex_destroy(&hbfacbChannel[i]->hw_lock);
                    free(hbfacbChannel[i]);
                }
                return -1;
            }
            if (hbfacbChannel[i]->dma != n)
                continue;
            if (!dmaAllocated) {
                dmaHandle = pciDma_alloc(n);
                hbfacbChannel[i]->dmaHandle = dmaHandle;
                dmaAllocated = 1;
                HBFACB_DEBUG(DB_LVL_PCM, "HBFACB: Attach DMA Channel %d to 0x%08x on device %d", hbfacbChannel[i]->dma,
                             dmaHandle, i);
            } else {
                hbfacbChannel[i]->dmaHandle = dmaHandle;
                HBFACB_DEBUG(DB_LVL_PCM, "HBFAB: ReAttach DMA Channel %d to 0x%08x on device %d", n, dmaHandle, i);
            }
            if (hbfacbChannel[i]->mode == HBFACB_MODE_DMA || hbfacbChannel[i]->mode == HBFACB_MODE_BOUNCE) {
                if (pciDma_useCpuBaseAddr(hbfacbChannel[i]->dmaHandle) == 1)
                    hbfacbChannel[i]->dmaAddr = pci_info.CpuBaseAddress[0] + optBaseAddr[i] + 0x8000;
                else
                    hbfacbChannel[i]->dmaAddr = pci_info.PciBaseAddress[0] + optBaseAddr[i] + 0x8000;
            }
        }
    }

    err = 0;
    for (i = 0; i < availChannelCount; i++) {
        err |= ado_pcm_create(card, optDeviceName[i], 2, optDeviceName[i], 0, NULL, NULL, 1, &hbfacbChannel[i]->cap,
                              &capture_funcs_cnl[i], &hbfacbChannel[i]->pcm);
        if (!err)
            ado_error("HBFACB: Port %s mapped at 0x%x IRQ=%d DMA=%d v=%d r=%d m=%s", optDeviceName[i],
                      hbfacbChannel[i]->dmaAddr, hbfacbChannel[i]->irq, hbfacbChannel[i]->dma,
                      hbfacbChannel[i]->cap.max_voices, hbfacbChannel[i]->rate, TRANSFER_MODES[hbfacbChannel[i]->mode]);
    }
    if (err) {
        ado_error("HBFACB: Unable to create pcm devices (%s)\n", strerror(errno));
        pthread_mutex_destroy(&hw->lock);
        free(hw);
        for (i = 0; i < availChannelCount; i++)
            free(hbfacbChannel[i]);
        return -1;
    }

    for (i = 0; i < availChannelCount; i++) {
        if ((err = ado_pcm_symname(hbfacbChannel[i]->pcm, 1, optDeviceName[i])) != 0)
            printf("HBFACB: opened (%s) with err=%d\n", optDeviceName[i], err);
    }

    if (hbfacb_nav_mixer(card, hw)) {
        ado_error("HBFACB: Unable to create mixer\n");
        pthread_mutex_destroy(&hw->lock);
        free(hw);
        for (i = 0; i < availChannelCount; i++)
            free(hbfacbChannel[i]);
        return -1;
    }

    for (i = 0; i < availChannelCount; i++) {
        ado_pcm_chn_mixer(hbfacbChannel[i]->pcm, ADO_PCM_CHANNEL_CAPTURE, hw->mixer,
                          ado_mixer_find_element(hw->mixer, SND_MIXER_ETYPE_CAPTURE1, "Control", 0),
                          ado_mixer_find_group(hw->mixer, "Control", 0));
    }

    for (i = 0; i < availChannelCount; i++)
        fpga_show_modulversion(hbfacbChannel[i]->regs);

    if (optWatchdog == 1) {
        if (pthread_create(NULL, NULL, hbfacb_watchdog, NULL)) {
            ado_error("HBFACB: Watchdog Thread creation error");
            return -1;
        }
    }
    if (ado_mutex_init(&intLock)) {
        ado_error("HBFAB: Can not create intLock Mutex");
        return -1;
    }
    return 0;
}
