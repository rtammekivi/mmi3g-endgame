#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "log.h"
#include "sdc_card.h"

static const char *init_error_str[] = { "no error",
                                        "GO IDLE command failed",
                                        "SEND IF COND command failed",
                                        "SD SEND OP COND command failed",
                                        "operation voltage incompatible",
                                        "powerup timeout",
                                        "SEND OP COND command failed",
                                        "unknown card type",
                                        "ALL SEND CID command failed",
                                        "SEND REL ADDR command failed",
                                        "SEND STATUS command failed",
                                        "SEND CSD command failed",
                                        "unknown specification",
                                        "SELECT DESELECT CARD command failed",
                                        "SET BLOCKLEN command failed",
                                        "SET BUS WIDTH command failed",
                                        "timeout waiting for TRAN state",
                                        "SEND EXT CSD command failed",
                                        "- no error message specified -" };
static const char *file_format_str[] = { "Hard disk-like FS with partition table",
                                         "DOS-FAT (floppy like) with boot sector only", "Universal File Format",
                                         "Others / Unknown" };
static const char *vdd_curr_min_str[] = { "1mA", "5mA", "10mA", "25mA", "35mA", "45mA", "80mA", "200mA" };
static const char *vdd_curr_max_str[] = { "0.5mA", "1mA", "5mA", "10mA", "25mA", "35mA", "60mA", "100mA" };
static const char *tran_unit_str[] = { "100kbit/s", "1Mbit/s",  "10Mbit/s", "100Mbit/s",
                                       "reserved",  "reserved", "reserved", "reserved" };
static const char *taac_unit_str[] = { "1ns", "10ns", "100ns", "1\265s", "10\265s", "100\265s", "1ms", "10ms" };
static const char *time_value_str[] = { "reserved", "1.0", "1.2", "1.3", "1.5", "2.0", "2.5", "3.0",
                                        "3.5",      "4.0", "4.5", "5.0", "5.5", "6.0", "7.0", "8.0" };
static uint32_t taac_unit[] = { 1, 1, 10, 100, 1000, 10000, 100000, 1000000 };
static uint32_t time_value[] = { 0, 10, 12, 13, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 70, 80 };
static uint32_t tran_unit[] = { 10000, 100000, 1000000, 10000000, 0, 0, 0, 0 };
static sdc_cmd_info_t cmd_info[] = {
    { 0, eNoResp, 0, eRno, "GO_IDLE_STATE" },
    { 1, eShortRespWoCrc, 1, eR3, "SEND_OP_COND" },
    { 2, eLongResp, 1, eR2, "ALL_SEND_CID" },
    { 3, eShortResp, 1, eR6, "SEND_RELATIVE_ADDR" },
    { 4, eNoResp, 0, eRno, "SET_DSR" },
    { 5, eShortRespWoCrc, 1, eR3, "SDIO_APP_OP_COND" },
    { 6, eShortRespWBusy, 2, eR1, "SWITCH" },
    { 7, eShortRespWBusy, 2, eR1, "SELECT/DESELECT CARD" },
    { 8, eShortRespWoCrc, 1, eR7, "SEND_IF_COND" },
    { 9, eLongResp, 2, eR2, "SEND_CSD" },
    { 10, eLongResp, 2, eR2, "SEND_CID" },
    { 11, eShortResp, 3, eR1, "READ_DATA_UNTIL_STOP" },
    { 12, eShortRespWBusy12, 2, eR1, "STOP_TRANSMISSION" },
    { 13, eShortResp, 2, eR1, "SEND_STATUS" },
    { 15, eNoResp, 2, eRno, "GO_INACTIVE_STATE" },
    { 16, eShortResp, 2, eR1, "SET_BLOCKLEN" },
    { 17, eWithDataRead, 3, eR1, "READ_SINGLE_BLOCK" },
    { 18, eWithMultDataRead, 3, eR1, "READ_MULTIPLE_BLOCK" },
    { 20, eShortResp, 3, eR1, "WRITE_DATA_UNTIL_STOP" },
    { 24, eWithDataWrite, 3, eR1, "WRITE_BLOCK" },
    { 25, eWithMultDataWrite, 3, eR1, "WRITE_MULTIPLE_BLOCK" },
    { 27, eWithDataWrite, 3, eR1, "PROGRAM_CSD" },
    { 28, eShortRespWBusy, 2, eR1, "SET_WRITE_PROT" },
    { 29, eShortRespWBusy, 2, eR1, "CLR_WRITE_PROT" },
    { 30, eWithDataRead, 3, eR1, "SEND_WRITE_PROT" },
    { 32, eShortResp, 2, eR1, "ERASE_WR_BLK_START" },
    { 33, eShortResp, 2, eR1, "ERASE_WR_BLK_END" },
    { 38, eShortRespWBusy, 2, eR1, "ERASE" },
    { 42, eWithDataWrite, 3, eR1, "LOCK_UNLOCK" },
    { 55, eShortResp, 2, eR1, "APP_CMD" },
    { 0x3706, eShortResp, 2, eR1, "SET_BUS_WIDTH" },
    { 0x370d, eWithDataRead, 3, eR1, "SD_STATUS" },
    { 0x3716, eWithDataRead, 3, eR1, "SEND_NUM_WR_BLOCKS" },
    { 0x3717, eShortResp, 2, eR1, "SET_WR_BLK_ERASE_COUNT" },
    { 0x3729, eShortRespWoCrc, 1, eR3, "SD_APP_OP_COND" },
    { 0x372a, eShortResp, 2, eR1, "SET_CLR_CARD_DETECT" },
    { 0x3733, eWithDataRead, 3, eR1, "SEND_SCR" },
    { 0x108, eWithDataRead, 3, eR1, "SEND_EXT_CSD" },
    { 0xffff, eNoResp, 0, eRno, NULL },
};

static inline sdc_cmd_info_t *find_cmd(uint16_t index)
{
    sdc_cmd_info_t *info = cmd_info;

    while (info->index != index && info->index != 0xffff)
        info++;
    return info->index == index ? info : NULL;
}

int sdcInitCrStruct(uint16_t index, sdc_cmd_t *cmd)
{
    sdc_cmd_info_t *info;

    ASSERT(cmd != NULL);
    if ((info = find_cmd(index)) == NULL) {
        LOG_ERROR("%s: command %4X could not be found", __FUNCTION__, index);
        return -1;
    }
    memset(cmd, 0, sizeof(*cmd));
    cmd->type = info->type;
    cmd->resp_type = info->resp_type;
    cmd->index = (uint8_t)index;
    return 0;
}

int sdcGetState(sdc_t *sdc)
{
    sdc_info_t *info;
    sdc_cmd_t cmd;
    int r;

    ASSERT(sdc != NULL);
    info = &sdc->info;
    sdcInitCrStruct(13, &cmd);
    cmd.arg.s.rca = info->rca;
    if ((r = sdcSendCmdHw(sdc, &cmd, 0)) != 0)
        return r;
    info->state = cmd.resp[1] >> 9 & 0xf;
    info->ready = cmd.resp[1] >> 8 & 1;
    return 0;
}

int sdcCheckOcr(sdc_t *sdc, uint32_t ocr)
{
    static const char *ocr_volt_str[] = { "1.45", "1.50", "1.55", "1.60", "1.65", "1.70", "1.80", "1.90", "2.00",
                                          "2.10", "2.20", "2.30", "2.40", "2.50", "2.60", "2.70", "2.80", "2.90",
                                          "3.00", "3.10", "3.20", "3.30", "3.40", "3.50", "3.60" };
    sdc_info_t *info = &sdc->info;
    sdc_cmd_t cmd;
    int lo, hi;

    for (lo = 0; lo <= 24 && !(ocr & (1 << lo)); lo++)
        ;
    for (hi = 24; hi >= 0 && !(ocr & (1 << hi)); hi--)
        ;
    if (lo <= hi)
        LOG(0, _SLOG_INFO, "Card's       Supply Range: %s V ... %s V", ocr_volt_str[lo], ocr_volt_str[hi + 1]);
    else
        LOG(0, _SLOG_INFO, "OCR=%d", ocr);
    if (!(ocr & 0x300000)) {
        LOG_ERROR("%s: Operation voltage of the card does not fit!", __FUNCTION__);
        sdcInitCrStruct(0, &cmd);
        sdcSendCmdHw(sdc, &cmd, 0);
        info->state = SDC_IDLE;
        return -1;
    }
    return 0;
}
