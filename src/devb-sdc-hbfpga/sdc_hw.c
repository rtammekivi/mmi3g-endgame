#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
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

uint32_t sdcGetDmaWindowSize(sdc_t *sdc)
{
    uint32_t size;

    ASSERT(sdc != NULL);
    size = 1 << sdc->dma_window;
    return size == 1 ? 0 : size;
}

int sdcWriteProtect(sdc_regs_t *regs)
{
    volatile sdc_ifcs_t ifcs;

    ASSERT(regs != NULL);
    ifcs.v = regs->ifcs.v;
    return ifcs.b.locked;
}

void sdcClockEna(sdc_t *sdc, int ena)
{
    sdc_regs_t *regs;

    ASSERT(sdc != NULL);
    regs = sdc->regs;
    if (ena) {
        if (sdc->clk_direct)
            regs->ctrl.b.clk_direct = 1;
        regs->ctrl.b.clk_ena = 1;
    } else {
        regs->ctrl.b.clk_ena = 0;
        regs->ctrl.b.clk_direct = 0;
    }
}

int sdcCardPresent(sdc_t *sdc, int slot, uint32_t *changed)
{
    sdc_regs_t *regs;
    volatile sdc_ifcs_t ifcs;
    int present;

    ASSERT(sdc != NULL);
    regs = sdc->regs;
    if (slot != 0)
        return 0;
    ifcs.v = regs->ifcs.v;
    regs->ifcs.v = ifcs.v;
    if (changed != NULL)
        *changed = ifcs.b.ins_flag;
    present = !ifcs.b.ins;
    if (!present)
        sdcClockEna(sdc, 0);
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

int sdcSetFreq(sdc_t *sdc, unsigned freq, unsigned clock, int flags, unsigned *actual)
{
    sdc_regs_t *regs;
    unsigned div;
    int ena;

    ASSERT(sdc != NULL);
    regs = sdc->regs;
    ena = regs->ctrl.b.clk_ena;
    sdcClockEna(sdc, 0);
    freq = min(freq, options.max_freq);
    div = clock / freq;
    div += clock % freq != 0;
    if (div <= 3) {
        if (flags & 1) {
            regs->ctrl.b.clk_direct = 1;
            sdc->clk_direct = 1;
            sdcClockEna(sdc, ena);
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
    sdc->clk_direct = 0;
    regs->clkdiv = div;
    sdcClockEna(sdc, ena);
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
    { 0, "eNoResp" },
    { 2, "eShortRespWoCrc" },
    { 3, "eLongResp" },
    { 6, "eShortResp" },
    { 0x0e, "eShortRespWBusy" },
    { 0x4e, "eShortRespWBusy12" },
    { 0x26, "eWithDataRead" },
    { 0x36, "eWithDataWrite" },
    { 0xa6, "eWithMultDataRead" },
    { 0xb6, "eWithMultDataWrite" },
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
