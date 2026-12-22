#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>
#include "log.h"
#include "sdc_card.h"

uint32_t sdc_size(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.blk_count;
}

uint32_t sdc_blk_size(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.blk_size;
}

const char *sdc_vend_id(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.name[0] ? sdc->info.name : "sdc";
}

char *sdc_prod_rev(sdc_t *sdc)
{
    static char rev[4];

    ASSERT(sdc != NULL);
    snprintf(rev, sizeof(rev), "%d.%d", sdc->info.rev >> 4, sdc->info.rev & 0xf);
    return rev;
}

int sdc_vend_spc(sdc_t *sdc)
{
    ASSERT(sdc != NULL);
    return sdc->info.oemid;
}

int sdc_await_state(sdc_t *sdc, sdc_state_t state, int timeout)
{
    sdc_info_t *info;
    static const char *state_str[] = { "Idle", "Ready", "Ident", "Stby",  "Tran",  "Date",  "eRcv",  "Prg",
                                       "Dis",  "Res9",  "Res10", "Res11", "Res12", "Res13", "Res14", "Res15" };
    uint64_t cpms = SYSPAGE_ENTRY(qtime)->cycles_per_sec / 1000;
    uint64_t start;
    int ms;
    int r;

    ASSERT(sdc != NULL);
    info = &sdc->info;
    start = ClockCycles();
    do {
        ms = (ClockCycles() - start) / cpms;
        if (ms > 9) {
            if (ms <= 99)
                nanospin_ns(500);
            else
                delay(1);
        }
        if ((r = sdcGetState(sdc)) != 0 || ms > timeout) {
            if (r != 0)
                LOG_ERROR("%s: error getting state", __FUNCTION__);
            else {
                LOG_ERROR("%s: timeout reaching state %s", __FUNCTION__, state_str[state]);
                LOG_ERROR("%s: state:%s ready_for_data:%d", __FUNCTION__, state_str[info->state], info->ready);
            }
            return EIO;
        }
    } while (info->state != state && (state != SDC_TRAN || !info->ready));
    if (sdc->hw.min_wait > ms)
        sdc->hw.min_wait = ms;
    if (sdc->hw.max_wait < ms)
        sdc->hw.max_wait = ms;
    sdc->hw.waits++;
    sdc->hw.wait_total += ms;
    return 0;
}

int sdc_txf_mr(sdc_t *sdc, uint32_t blkno, uint32_t blkcnt, int write)
{
    sdc_info_t *info;
    dx_t *dx;
    sdc_cmd_t cmd;
    int r;

    ASSERT(sdc != NULL);
    dx = &sdc->dx;
    info = &sdc->info;
    LOG(2, _SLOG_DEBUG1, "%s: %s blkno:%d blkcnt:%d", __FUNCTION__, write ? "write" : "read", blkno, blkcnt);
    if (options.clock_gate == 1)
        sdcClockEna(sdc->ext, 1);
    if (blkcnt > 1) {
        dx->dma = 1;
        sdcInitCrStruct(write ? 25 : 18, &cmd);
    } else {
        dx->dma = 0;
        sdcInitCrStruct(write ? 24 : 17, &cmd);
    }
    switch (info->type) {
    case SDC_CARD_MMC:
    case SDC_CARD_SD:
        cmd.arg.v = blkno * info->blk_size;
        break;
    case SDC_CARD_SDHC:
    case SDC_CARD_6:
        cmd.arg.v = blkno;
        break;
    case SDC_CARD_3:
    case SDC_CARD_5:
        break;
    }
    cmd.dlen = blkcnt;
    sdcSetLevel(sdc->hw.regs, info->blk_size);
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0) {
        LOG_ERROR("%s: error sending transfer command", __FUNCTION__);
        if (options.clock_gate == 1)
            sdcClockEna(sdc->ext, 0);
        return EIO;
    }
    if ((r = sdcTxfDataMrHw(sdc, dx, write)) != 0)
        LOG_ERROR("%s: error %sing data", __FUNCTION__, write ? "writ" : "read");
    if (blkcnt > 1) {
        sdcInitCrStruct(12, &cmd);
        if (sdcSendCmdHw(sdc, &cmd, 0) != 0) {
            LOG_ERROR("%s: error sending STOP_TRANSMISSION command", __FUNCTION__);
            if (options.clock_gate == 1)
                sdcClockEna(sdc->ext, 0);
            return EIO;
        }
    }
    if (sdc_await_state(sdc, SDC_TRAN, 5000) != 0) {
        if (options.clock_gate == 1)
            sdcClockEna(sdc->ext, 0);
        return EIO;
    }
    if (options.clock_gate == 1)
        sdcClockEna(sdc->ext, 0);
    return r != 0 ? EIO : 0;
}
