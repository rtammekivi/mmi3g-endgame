#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>
#include <time.h>
#include <unistd.h>
#include "log.h"
#include "bitmask.h"
#include "module.h"
#include "sdc_hw.h"

static const char ifcs_bits[] =
    "\177\020b\0ON\0f\001\002VSEL\0b\005INS_IRQEN\0b\007INS_FLAG\0b\014LOCKED\0b\015INS\0";
static const char flag_bits[] =
    "\177\020b\0cmd_rdy\0b\001error_data_access\0b\003crc_fail_data\0b\004crctok_fail\0b\005crc_fail_resp\0"
    "b\006torty_int\0b\010sdio_int\0b\011timeout_ncr\0b\012timeout_nac\0b\013timeout_busy_data\0"
    "b\014timeout_busy_cr\0b\015resp_frame_err\0b\016data_frame_err\0b\017dt_rdy\0b\021fifo_empty\0"
    "b\022fifo_full\0b\023level_low\0b\024level_high\0";
static const char stat_bits[] =
    "\177\020b\0busy\0b\001error\0b\002fifo_empty\0b\003fifo_full\0b\004level_low\0b\005level_high\0"
    "b\006crc_fail\0b\007timeout\0b\010resp_empty\0b\011resp_full\0b\012cmd_empty\0b\013cmd_full\0"
    "b\015crx_busy\0b\016dx_busy\0b\017dt_run\0";

void sdcDumpRegs(const char *name, sdc_regs_t *regs)
{
    ASSERT(name != NULL && regs != NULL);
    LOG(0, _SLOG_DEBUG2, "%s: ctrl:%x stat:%x ien:%x flag:%x ifcs:%x", name, regs->ctrl.v, regs->stat.v, regs->ien.v,
        regs->flag.v, regs->ifcs.v);
}

void sdcDelay(int ms)
{
    delay(ms);
}

char *sdcFlagStr(sdc_regs_t *regs, char *s, int size)
{
    if (regs == NULL)
        return NULL;
    bitmask_snprintf(regs->flag.v, flag_bits, s, size);
    return s;
}

char *sdcStatStr(sdc_regs_t *regs, char *s, int size)
{
    if (regs == NULL)
        return NULL;
    bitmask_snprintf(regs->stat.v, stat_bits, s, size);
    return s;
}

char *sdcIfcsStr(sdc_regs_t *regs, char *s, int size)
{
    if (regs == NULL)
        return NULL;
    bitmask_snprintf(regs->ifcs.v, ifcs_bits, s, size);
    return s;
}

int sdcSetLevel(sdc_regs_t *regs, uint32_t level)
{
    if (regs == NULL)
        return -1;
    regs->level = level;
    return 0;
}

int sdcSetDlen(sdc_regs_t *regs, uint32_t dlen)
{
    if (regs == NULL)
        return -1;
    regs->dlen = dlen;
    return 0;
}

uint32_t sdcSwap32(uint32_t v)
{
    return v >> 24 | (v >> 8 & 0xff00) | (v << 8 & 0xff0000) | v << 24;
}

int sdcRegsSize(void)
{
    return 0x60;
}

const char *sdcVersion(sdc_regs_t *regs)
{
    if (regs == NULL)
        return NULL;
    return module_version(&regs->version);
}

int sdcInitHw(sdc_regs_t *regs)
{
    if (regs == NULL)
        return -1;
    regs->ctrl.b.rst = 1;
    regs->ctrl.v = 0;
    delay(10);
    regs->ifcs.b.ins_flag = 1;
    regs->clkdiv = 0xa5;
    regs->ctrl.b.fifo_rst = 1;
    regs->ctrl.b.crc_en = 1;
    regs->level = 512;
    regs->ctrl.b.clk_on = 1;
    sdcDumpRegs(__FUNCTION__, regs);
    return 0;
}

uint32_t sdcGetDmaWindowSize(sdc_regs_t *regs)
{
    uint32_t size;

    ASSERT(regs != NULL);
    size = 1 << regs->dma_window;
    return size == 1 ? 0 : size;
}

int sdcWriteProtect(sdc_regs_t *regs)
{
    volatile sdc_ifcs_t ifcs;

    ASSERT(regs != NULL);
    ifcs.v = regs->ifcs.v;
    return ifcs.b.locked;
}

void sdcClockEna(sdc_ext_t *ext, int ena)
{
    sdc_regs_t *regs;

    ASSERT(ext != NULL);
    regs = ext->regs;
    if (ena) {
        if (ext->clk_direct)
            regs->ctrl.b.clk_direct = 1;
        regs->ctrl.b.clk_ena = 1;
    } else {
        regs->ctrl.b.clk_ena = 0;
        regs->ctrl.b.clk_direct = 0;
    }
}

int sdcCardPresent(sdc_ext_t *ext, int slot, uint32_t *changed)
{
    sdc_regs_t *regs;
    volatile sdc_ifcs_t ifcs;
    int present;

    ASSERT(ext != NULL);
    regs = ext->regs;
    if (slot != 0)
        return 0;
    ifcs.v = regs->ifcs.v;
    regs->ifcs.v = ifcs.v;
    if (changed != NULL)
        *changed = ifcs.b.ins_flag;
    present = !ifcs.b.ins;
    if (!present)
        sdcClockEna(ext, 0);
    return present;
}

int sdcCardDetect(sdc_regs_t *regs)
{
    sdc_ifcs_t ifcs;
    int detect;

    ASSERT(regs != NULL);
    ifcs.v = regs->ifcs.v;
    detect = ifcs.b.ins_flag;
    if (detect) {
        detect = ifcs.b.ins_irqen ? detect : 0;
        ifcs.b.ins_flag = 0;
        ifcs.b.ins_irqen = 0;
        regs->ifcs.v = ifcs.v;
    }
    return detect;
}

void sdcCardDetect_Disable(sdc_regs_t *regs)
{
    sdc_ifcs_t ifcs;

    ASSERT(regs != NULL);
    ifcs.v = regs->ifcs.v;
    ifcs.b.ins_flag = 1;
    ifcs.b.ins_irqen = 0;
    regs->ifcs.v = ifcs.v;
}

void sdcCardDetect_Enable(sdc_regs_t *regs)
{
    sdc_ifcs_t ifcs;

    ASSERT(regs != NULL);
    ifcs.v = regs->ifcs.v;
    ifcs.b.ins_flag = 0;
    ifcs.b.ins_irqen = 1;
    regs->ifcs.v = ifcs.v;
}

int sdcCmdRdy(sdc_regs_t *regs)
{
    int rdy;

    ASSERT(regs != NULL);
    rdy = regs->flag.b.cmd_rdy;
    if (rdy) {
        regs->flag.b.cmd_rdy = 1;
        regs->ien.b.cmd_rdy = 0;
    }
    return rdy;
}

void sdcCmdRdy_Disable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->ien.b.cmd_rdy = 0;
    regs->flag.b.cmd_rdy = 1;
}

void sdcCmdRdy_Enable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->flag.b.cmd_rdy = 1;
    regs->ien.b.cmd_rdy = 1;
}

int sdcLevelLow(sdc_regs_t *regs)
{
    int level;

    ASSERT(regs != NULL);
    if (!regs->ien.b.level_low)
        return 0;
    level = regs->stat.b.level_low;
    if (level)
        regs->ien.b.level_low = 0;
    return level;
}

void sdcLevelLow_Disable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->ien.b.level_low = 0;
}

void sdcLevelLow_Enable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->ien.b.level_low = 1;
}

int sdcLevelHigh(sdc_regs_t *regs)
{
    int level;

    ASSERT(regs != NULL);
    if (!regs->ien.b.level_high)
        return 0;
    level = regs->stat.b.level_high;
    if (level)
        regs->ien.b.level_high = 0;
    return level;
}

void sdcLevelHigh_Disable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->ien.b.level_high = 0;
}

void sdcLevelHigh_Enable(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    regs->ien.b.level_high = 1;
}

int sdcSetFreq(sdc_ext_t *ext, unsigned freq, unsigned clock, int flags, unsigned *actual)
{
    sdc_regs_t *regs;
    unsigned div;
    int ena;

    ASSERT(ext != NULL);
    regs = ext->regs;
    ena = regs->ctrl.b.clk_ena;
    sdcClockEna(ext, 0);
    freq = min(freq, options.max_freq);
    div = clock / freq;
    div += clock % freq != 0;
    if (div <= 3) {
        if (flags & 1) {
            regs->ctrl.b.clk_direct = 1;
            ext->clk_direct = 1;
            sdcClockEna(ext, ena);
            sdcDelay(100);
            LOG(0, _SLOG_NOTICE, "%s: SDC clock: %dHz", __FUNCTION__, clock / 3);
            if (actual != NULL)
                *actual = clock / 3;
            return 0;
        }
        div = 4;
    }
    div = (div + 1) >> 1;
    if (div > 255)
        div = 255;
    regs->ctrl.b.clk_direct = 0;
    ext->clk_direct = 0;
    regs->clkdiv = div;
    sdcClockEna(ext, ena);
    sdcDelay(100);
    LOG(0, _SLOG_NOTICE, "%s: SDC clock: %dHz", __FUNCTION__, (clock >> 1) / div);
    if (actual != NULL)
        *actual = (clock >> 1) / div;
    return 0;
}

int sdcSetPower(sdc_regs_t *regs, int on)
{
    ASSERT(regs != NULL);
    regs->ifcs.b.on = on != 0;
    return 0;
}

typedef struct {
    int value;
    const char *name;
} name_t;

typedef struct {
    char *s;
    int size;
    int len;
    char buf[80];
} line_t;

static const name_t cmd_types[] = {
    { eNoResp, "eNoResp" },
    { eShortRespWoCrc, "eShortRespWoCrc" },
    { eLongResp, "eLongResp" },
    { eShortResp, "eShortResp" },
    { eShortRespWBusy, "eShortRespWBusy" },
    { eShortRespWBusy12, "eShortRespWBusy12" },
    { eWithDataRead, "eWithDataRead" },
    { eWithDataWrite, "eWithDataWrite" },
    { eWithMultDataRead, "eWithMultDataRead" },
    { eWithMultDataWrite, "eWithMultDataWrite" },
    { -1, "--unknown--" },
};

void sdcDumpCmd(const sdc_cmd_t *cmd)
{
    line_t line;
    int i;

    line.s = line.buf;
    line.size = sizeof(line.buf);
    line.len = 0;
    line.len += snprintf(line.s + line.len, line.size - line.len, "Cmd : ");
    line.len += snprintf(line.s + line.len, line.size - line.len, "%02d:%08X ", cmd->index, cmd->arg.v);
    for (i = 0; cmd_types[i].value != -1; i++)
        if (cmd_types[i].value == cmd->type)
            break;
    line.len += snprintf(line.s + line.len, line.size - line.len, cmd_types[i].name);
    LOG(0, _SLOG_DEBUG2, line.s);
}

int sdcFlagErr(sdc_regs_t *regs)
{
    ASSERT(regs != NULL);
    if (regs->flag.v & 0x7e7a)
        return 1;
    return 0;
}

void sdcReinitCard(sdc_t *sdc)
{
    sdc_ext_t *ext;
    struct sigevent *event;

    ASSERT(sdc != NULL);
    ext = sdc->ext;
    event = &ext->event;
    LOG(0, _SLOG_INFO, "%s: ==> start card reinitialization", __FUNCTION__);
    ext->reinit = 1;
    MsgSendPulse(event->sigev_coid, event->sigev_priority, event->sigev_code, event->sigev_value.sival_int);
}

int sdcSendCmdHw(sdc_t *sdc, sdc_cmd_t *cmd, int quiet)
{
    uint32_t resp[5];
    char flags[80];
    sdc_regs_t *regs;
    int r, i;

    ASSERT(sdc != NULL && cmd != NULL);
    regs = sdc->hw.regs;
    if (options.level > 4)
        sdcDumpCmd(cmd);
    regs->ctrl.b.fifo_rst = 1;
    regs->ctrl.b.crc_en = 1;
    regs->flag.v = 0xffff;
    regs->timeout_busy = 0xff;
    regs->timeout_nac = 0xff;
    regs->timeout_ncr = 0xff;
    switch (cmd->type) {
    case eNoResp:
    case eShortRespWoCrc:
    case eLongResp:
    case eShortResp:
    case eShortRespWBusy:
    case eShortRespWBusy12:
        break;
    case eWithDataRead:
    case eWithMultDataRead:
        regs->timeout = sdc->hw.rd_timeout;
        regs->ctrl.b.dt_read = 1;
        break;
    case eWithDataWrite:
    case eWithMultDataWrite:
        regs->timeout = sdc->hw.wr_timeout;
        regs->ctrl.b.dt_read = 0;
        break;
    default:
        LOG_ERROR("%s: Command type %4x not (not yet) supported", __FUNCTION__, cmd->type);
        sdcDumpCmd(cmd);
        return -1;
    }
    regs->cmd = ((cmd->index | 0x40) & 0xff) | (cmd->arg.v >> 16 & 0xff00) | (cmd->arg.v & 0xff0000) |
                (cmd->arg.v >> 8 & 0xff) << 24;
    regs->cmd = cmd->arg.v & 0xff;
    regs->cmd_type = cmd->type;
    switch (cmd->type) {
    case eWithDataRead:
        regs->ctrl.b.dt_read = 1;
        regs->dlen = 0;
        break;
    case eWithDataWrite:
        regs->ctrl.b.dt_read = 0;
        regs->dlen = 0;
        break;
    case eWithMultDataRead:
        regs->ctrl.b.dt_read = 1;
        regs->dlen = cmd->dlen;
        break;
    case eWithMultDataWrite:
        regs->ctrl.b.dt_read = 0;
        regs->dlen = cmd->dlen;
        break;
    }
    regs->ctrl.b.dt_run = 1;
    struct timespec ts = { 0, 0 };
    ts.tv_sec = time(NULL) + 2;
    while ((r = pthread_mutex_lock(&sdc_event.mutex)) == EAGAIN)
        ;
    if (r != 0) {
        LOG_ERROR("%s: pthread_mutex_lock(): %s", __FUNCTION__, strerror(errno));
        sdcDumpCmd(cmd);
        return -1;
    }
    sdcCmdRdy_Enable(regs);
    sdc_event.state = 0;
    regs->ctrl.b.cmd_start = 1;
    while (sdc_event.state == 0) {
        while ((r = pthread_cond_timedwait(&sdc_event.cond, &sdc_event.mutex, &ts)) == EAGAIN)
            ;
        if (r != 0) {
            if (r == ETIMEDOUT) {
                LOG_ERROR("%s: Timeout while waiting for CmdRdy", __FUNCTION__);
                sdcDumpCmd(cmd);
                pthread_mutex_unlock(&sdc_event.mutex);
                LOG_ERROR("%s: !!! fatal error SDCard interrupt timed out !!!", __FUNCTION__);
                sdcReinitCard(sdc);
                return -1;
            } else {
                LOG_ERROR("%s: pthread_mutex_unlock(): %s", __FUNCTION__, strerror(errno));
                sdcDumpCmd(cmd);
                pthread_mutex_unlock(&sdc_event.mutex);
                return -1;
            }
        }
    }
    if (pthread_mutex_unlock(&sdc_event.mutex) != 0) {
        LOG_ERROR("%s: pthread_mutex_unlock(): %s", __FUNCTION__, strerror(errno));
        sdcDumpCmd(cmd);
        return -1;
    }
    if (sdc_event.state < 0) {
        LOG_ERROR("%s:command aborted due to card removal", __FUNCTION__);
        return -1;
    }
    if (sdcFlagErr(regs)) {
        if (!quiet)
            LOG_ERROR("%s: Flag register indicates an error: %s", __FUNCTION__,
                      sdcFlagStr(regs, flags, sizeof(flags)));
        sdcDumpCmd(cmd);
        return -1;
    }
    if (cmd->type != eNoResp) {
        if (cmd->type == eLongResp) {
            for (i = 0; i < 4; i++)
                resp[i] = sdcSwap32(regs->resp);
            cmd->resp[0] = resp[0] >> 24;
            cmd->resp[1] = resp[0] << 8 | resp[1] >> 24;
            cmd->resp[2] = resp[1] << 8 | resp[2] >> 24;
            cmd->resp[3] = resp[2] << 8 | resp[3] >> 24;
            cmd->resp[4] = resp[3] << 8;
        } else {
            for (i = 0; i < 2; i++)
                resp[i] = sdcSwap32(regs->resp);
            cmd->resp[0] = resp[0] >> 24;
            cmd->resp[1] = resp[0] << 8 | resp[1] >> 24;
            cmd->resp[2] = resp[1] >> 16 & 0xff;
        }
    }
    regs->ctrl.b.resp_rst = 1;
    if (options.level > 4) {
        static const name_t resp_types[] = {
            { eRno, "eRno" }, { eR1, "eR1" }, { eR2, "eR2" }, { eR3, "eR3" }, { eR6, "eR6" }, { -1, "--unknown--" },
        };
        line_t line;
        int i;

        line.s = line.buf;
        line.size = sizeof(line.buf);
        line.len = 0;
        line.len += snprintf(line.s + line.len, line.size - line.len, "Resp: ");
        switch (cmd->resp_type) {
        case eRno:
            break;
        case eR1:
        case eR3:
        case eR6:
            line.len += snprintf(line.s + line.len, line.size - line.len, "%02d:%08X ", cmd->resp[0], cmd->resp[1]);
            break;
        default:
            line.len += snprintf(line.s + line.len, line.size - line.len, "%02d:%08X%08X%08X%08X ", cmd->resp[0],
                                 cmd->resp[1], cmd->resp[2], cmd->resp[3], cmd->resp[4]);
            break;
        }
        for (i = 0; resp_types[i].value != -1; i++)
            if (resp_types[i].value == cmd->resp_type)
                break;
        line.len += snprintf(line.s + line.len, line.size - line.len, resp_types[i].name);
        LOG(5, _SLOG_DEBUG2, line.s);
    }
    return 0;
}

int sdcSendACmdHw(sdc_t *sdc, uint16_t rca, sdc_cmd_t *cmd)
{
    int r;

    ASSERT(sdc != NULL && cmd != NULL);
    sdc_cmd_t acmd;
    memset(&acmd, 0, sizeof(acmd));
    acmd.type = eShortResp;
    acmd.resp_type = eR1;
    acmd.index = 55;
    acmd.arg.s.rca = rca;
    if ((r = sdcSendCmdHw(sdc, &acmd, 0)) != 0)
        return r;
    return sdcSendCmdHw(sdc, cmd, 0);
}

int sdcTxfDataMrHw(sdc_t *sdc, dx_t *dx, int write)
{
    char flags[80];
    sdc_ext_t *ext;
    sdc_regs_t *regs;
    int i;

    ASSERT(sdc != NULL && dx != NULL);
    regs = sdc->hw.regs;
    ext = sdc->ext;
    dx->cur = 0;
    if (ext->dma != NULL && dx->dma == 1) {
        uint64_t cps = SYSPAGE_ENTRY(qtime)->cycles_per_sec;
        uint64_t start;

        LOG_INFO("%s: start DMA transfer", __FUNCTION__);
        start = ClockCycles();
        if (pciDma_transferChain(ext->dma, (write ? 1 : 0) | (ext->dma_size ? 0 : 0x40) | (ext->dma_size ? 0 : 0x200),
                                 (pcidma_next_t)dx_pcidma_reload, dx) != 0) {
            pciDma_dumpState(ext->dma, "sdcTxfDataMrHw: DMA transfer failed");
            return -1;
        }
        LOG_INFO("%s: DMA transfer finished after %lldms", __FUNCTION__, (ClockCycles() - start) / (cps / 1000));
    } else {
        uint64_t cps = SYSPAGE_ENTRY(qtime)->cycles_per_sec;
        uint64_t start;

        LOG_INFO("%s: start PIO transfer", __FUNCTION__);
        start = ClockCycles();
        if ((write ? dx_pio_write(dx) : dx_pio_read(dx)) != 0) {
            LOG_ERROR("%s: PIO transfer failed", __FUNCTION__);
            return -2;
        }
        LOG_INFO("%s: PIO transfer finished after %lldms", __FUNCTION__, (ClockCycles() - start) / (cps / 1000));
    }
    if (write) {
        for (i = 0; regs->stat.b.dt_run;) {
            regs->stat.b.busy;
            sdcDelay(1);
            if (++i > 500) {
                LOG_ERROR("%s: Timeout while writing data.", __FUNCTION__);
                if (sdcFlagErr(regs))
                    LOG_ERROR("%s: Flag register indicates an error: %s", __FUNCTION__,
                              sdcFlagStr(regs, flags, sizeof(flags)));
                return -4;
            }
        }
    }
    if (sdcFlagErr(regs)) {
        LOG_ERROR("%s: Flag register indicates an error: %s", __FUNCTION__, sdcFlagStr(regs, flags, sizeof(flags)));
        return -5;
    }
    return 0;
}

int sdcSetDataBitWidth(sdc_regs_t *regs, uint8_t wide)
{
    ASSERT(regs != NULL);
    regs->ctrl.b.bus_wide = wide != 0;
    return 0;
}
