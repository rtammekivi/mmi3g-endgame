#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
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
static const char *vdd_curr_max_str[] = { "1mA", "5mA", "10mA", "25mA", "35mA", "45mA", "80mA", "200mA" };
static const char *vdd_curr_min_str[] = { "0.5mA", "1mA", "5mA", "10mA", "25mA", "35mA", "60mA", "100mA" };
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

typedef struct {
    uint32_t tran_speed : 8;
    uint32_t nsac : 8;
    uint32_t taac : 8;
    uint32_t : 6;
    uint32_t structure : 2;
    uint32_t c_size_hi : 10;
    uint32_t : 2;
    uint32_t dsr_imp : 1;
    uint32_t read_bl_misalign : 1;
    uint32_t write_bl_misalign : 1;
    uint32_t read_bl_partial : 1;
    uint32_t read_bl_len : 4;
    uint32_t ccc : 12;
    uint32_t wp_grp_size : 5;
    uint32_t erase_grp_mult : 5;
    uint32_t erase_grp_size : 5;
    uint32_t c_size_mult : 3;
    uint32_t vdd_w_curr_max : 3;
    uint32_t vdd_w_curr_min : 3;
    uint32_t vdd_r_curr_max : 3;
    uint32_t vdd_r_curr_min : 3;
    uint32_t c_size_lo : 2;
    uint32_t : 10;
    uint32_t file_format : 2;
    uint32_t tmp_write_protect : 1;
    uint32_t perm_write_protect : 1;
    uint32_t copy : 1;
    uint32_t file_format_grp : 1;
    uint32_t : 5;
    uint32_t write_bl_partial : 1;
    uint32_t write_bl_len : 4;
    uint32_t r2w_factor : 3;
    uint32_t : 2;
    uint32_t wp_grp_enable : 1;
} csd_mmc_t;

typedef struct {
    uint32_t tran_speed : 8;
    uint32_t nsac : 8;
    uint32_t taac : 8;
    uint32_t : 6;
    uint32_t structure : 2;
    uint32_t c_size_hi : 10;
    uint32_t : 2;
    uint32_t dsr_imp : 1;
    uint32_t read_bl_misalign : 1;
    uint32_t write_bl_misalign : 1;
    uint32_t read_bl_partial : 1;
    uint32_t read_bl_len : 4;
    uint32_t ccc : 12;
    uint32_t wp_grp_size : 7;
    uint32_t sector_size : 7;
    uint32_t erase_bl_ena : 1;
    uint32_t c_size_mult : 3;
    uint32_t vdd_w_curr_max : 3;
    uint32_t vdd_w_curr_min : 3;
    uint32_t vdd_r_curr_max : 3;
    uint32_t vdd_r_curr_min : 3;
    uint32_t c_size_lo : 2;
    uint32_t : 10;
    uint32_t file_format : 2;
    uint32_t tmp_write_protect : 1;
    uint32_t perm_write_protect : 1;
    uint32_t copy : 1;
    uint32_t file_format_grp : 1;
    uint32_t : 5;
    uint32_t write_bl_partial : 1;
    uint32_t write_bl_len : 4;
    uint32_t r2w_factor : 3;
    uint32_t : 2;
    uint32_t wp_grp_enable : 1;
} csd_v1_t;

typedef struct {
    uint32_t tran_speed : 8;
    uint32_t nsac : 8;
    uint32_t taac : 8;
    uint32_t : 6;
    uint32_t structure : 2;
    uint32_t c_size_hi : 6;
    uint32_t : 6;
    uint32_t dsr_imp : 1;
    uint32_t read_bl_misalign : 1;
    uint32_t write_bl_misalign : 1;
    uint32_t read_bl_partial : 1;
    uint32_t read_bl_len : 4;
    uint32_t ccc : 12;
    uint32_t wp_grp_size : 7;
    uint32_t sector_size : 7;
    uint32_t erase_bl_ena : 1;
    uint32_t : 1;
    uint32_t c_size_lo : 16;
    uint32_t : 10;
    uint32_t file_format : 2;
    uint32_t tmp_write_protect : 1;
    uint32_t perm_write_protect : 1;
    uint32_t copy : 1;
    uint32_t file_format_grp : 1;
    uint32_t : 5;
    uint32_t write_bl_partial : 1;
    uint32_t write_bl_len : 4;
    uint32_t r2w_factor : 3;
    uint32_t : 2;
    uint32_t wp_grp_enable : 1;
} csd_v2_t;

typedef struct {
    char *buf;
    int size;
    int len;
} strbuf_t;

#define CSD_C_SIZE(csd) (((csd)->c_size_hi << 2) + (csd)->c_size_lo)
#define LOG_DUMP(args...) LOG(5, _SLOG_DEBUG2, ##args)
#define YES_NO(flag) ((flag) ? "true" : "false")
#define DUMP_CCC(csd, text, s, i)                                                                                    \
    LOG_DUMP("      Supported Command Classes:");                                                                    \
    do {                                                                                                             \
        s.buf = text;                                                                                                \
        s.size = sizeof(text);                                                                                       \
        s.len = 0;                                                                                                   \
        s.len += snprintf(text, sizeof(text), "         CCC = ");                                                    \
        for (i = 0; i < 12; i++)                                                                                     \
            if ((csd)->ccc >> i & 1)                                                                              \
                s.len += snprintf(s.buf + s.len, s.size - s.len, " %d", i);                                          \
        LOG_DUMP(s.buf);                                                                                             \
    } while (0)
#define DUMP_TIMING(csd)                                                                                             \
    do {                                                                                                             \
        LOG_DUMP("      Timing:");                                                                                   \
        LOG_DUMP("         TAAC       = %s * %s", time_value_str[(csd)->taac >> 3],                               \
                 taac_unit_str[(csd)->taac & 7]);                                                                 \
        LOG_DUMP("         NSAC       = %d", (csd)->nsac);                                                        \
        LOG_DUMP("         TRAN_SPEED = %s * %s", time_value_str[(csd)->tran_speed >> 3],                         \
                 tran_unit_str[(csd)->tran_speed & 7]);                                                           \
        LOG_DUMP("         R2W_FACTOR = %d", 1 << (csd)->r2w_factor);                                             \
    } while (0)
#define DUMP_CURRENT(csd)                                                                                            \
    do {                                                                                                             \
        LOG_DUMP("      Current:");                                                                                  \
        LOG_DUMP("         VDD_R_CURR_MIN = %s", vdd_curr_min_str[(csd)->vdd_r_curr_min]);                        \
        LOG_DUMP("         VDD_R_CURR_MAX = %s", vdd_curr_max_str[(csd)->vdd_r_curr_max]);                        \
        LOG_DUMP("         VDD_W_CURR_MIN = %s", vdd_curr_min_str[(csd)->vdd_w_curr_min]);                        \
        LOG_DUMP("         VDD_W_CURR_MAX = %s", vdd_curr_max_str[(csd)->vdd_w_curr_max]);                        \
    } while (0)
#define DUMP_FILE_FORMAT(csd)                                                                                        \
    do {                                                                                                             \
        LOG_DUMP("      File Format:");                                                                              \
        LOG_DUMP("         FILE_FORMAT_GRP = %d", (csd)->file_format_grp);                                        \
        LOG_DUMP("         FILE_FORMAT     = %s", file_format_str[(csd)->file_format]);                           \
    } while (0)
#define DUMP_ACCESS_FLAGS(csd)                                                                                       \
    do {                                                                                                             \
        LOG_DUMP("      Flags:");                                                                                    \
        LOG_DUMP("         READ_BL_PARTIAL    = %s", YES_NO((csd)->read_bl_partial));                             \
        LOG_DUMP("         WRITE_BL_PARTIAL   = %s", YES_NO((csd)->write_bl_partial));                            \
        LOG_DUMP("         READ_BL_MISALIGN   = %s", YES_NO((csd)->read_bl_misalign));                            \
        LOG_DUMP("         WRITE_BL_MISALIGN  = %s", YES_NO((csd)->write_bl_misalign));                           \
        LOG_DUMP("         DSR_IMP            = %s", YES_NO((csd)->dsr_imp));                                     \
    } while (0)
#define DUMP_PROTECT_FLAGS(csd)                                                                                      \
    do {                                                                                                             \
        LOG_DUMP("         WP_GRP_ENABLE      = %s", YES_NO((csd)->wp_grp_enable));                               \
        LOG_DUMP("         COPY               = %s", YES_NO((csd)->copy));                                        \
        LOG_DUMP("         PERM_WRITE_PROTECT = %s", YES_NO((csd)->perm_write_protect));                          \
        LOG_DUMP("         TMP_WRITE_PROTECT  = %s", YES_NO((csd)->tmp_write_protect));                           \
    } while (0)

static int sdcDumpMmcCsd(const sdc_info_t *info, const uint32_t *resp)
{
    const csd_mmc_t *csd = (const csd_mmc_t *)&resp[1];
    uint32_t blk_len;
    uint32_t mult;
    uint32_t blocks;
    uint64_t capacity;
    char text[80];
    strbuf_t s;
    int i;

    LOG_DUMP("   CSD structure: %d (Version 1.%d)", csd->structure, csd->structure);
    if (csd->structure > 2) {
        LOG(0, _SLOG_INFO, "CSD structure Version 1.%d is not supported", csd->structure);
        return -1;
    }
    LOG_DUMP("      Size Information:");
    blk_len = 1 << csd->read_bl_len;
    mult = 1 << (csd->c_size_mult + 2);
    blocks = (CSD_C_SIZE(csd) + 1) * mult;
    capacity = (uint64_t)blocks * blk_len;
    LOG_DUMP("         capacity     = %lluByte (%u * %uByte)", capacity, blocks, blk_len);
    LOG_DUMP("         C_SIZE       = %d", CSD_C_SIZE(csd));
    LOG_DUMP("         C_SIZE_MULT  = %d", csd->c_size_mult);
    LOG_DUMP("         READ_BL_LEN  = %d", 1 << csd->read_bl_len);
    LOG_DUMP("         WRITE_BL_LEN = %d", 1 << csd->write_bl_len);
    LOG_DUMP("         WP_GRP_SIZE  = %d", csd->wp_grp_size + 1);
    DUMP_CCC(csd, text, s, i);
    DUMP_TIMING(csd);
    DUMP_CURRENT(csd);
    DUMP_FILE_FORMAT(csd);
    DUMP_ACCESS_FLAGS(csd);
    DUMP_PROTECT_FLAGS(csd);
    return 0;
}

int sdcDumpCsd(const sdc_info_t *info, const uint32_t *resp)
{
    const csd_v1_t *csd;
    const csd_v2_t *csd2;
    uint32_t blk_len;
    uint32_t mult;
    uint32_t blocks;
    uint64_t capacity;
    char text[80];
    strbuf_t s;
    int i;
    int r = 0;

    if (options.level < 5)
        return 0;
    switch (info->type) {
    default:
        LOG_ERROR("Unknown Card Type");
        return -1;
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        csd = (const csd_v1_t *)&resp[1];
        switch (csd->structure) {
        default:
            LOG_ERROR("Unknown CSD register format %d.", csd->structure);
            r = -1;
            break;
        case 0:
            LOG_DUMP("   CSD structure: %d (Version 1.0)", csd->structure);
            LOG_DUMP("      Size Information:");
            blk_len = 1 << csd->read_bl_len;
            mult = 1 << (csd->c_size_mult + 2);
            blocks = (CSD_C_SIZE(csd) + 1) * mult;
            capacity = (uint64_t)blocks * blk_len;
            LOG_DUMP("         capacity     = %lluByte (%u * %uByte)", capacity, blocks, blk_len);
            LOG_DUMP("         C_SIZE       = %d", CSD_C_SIZE(csd));
            LOG_DUMP("         C_SIZE_MULT  = %d", csd->c_size_mult);
            LOG_DUMP("         SECTOR_SIZE  = %d", csd->sector_size + 1);
            LOG_DUMP("         READ_BL_LEN  = %d", 1 << csd->read_bl_len);
            LOG_DUMP("         WRITE_BL_LEN = %d", 1 << csd->write_bl_len);
            LOG_DUMP("         WP_GRP_SIZE  = %d", csd->wp_grp_size + 1);
            DUMP_CCC(csd, text, s, i);
            DUMP_TIMING(csd);
            DUMP_CURRENT(csd);
            DUMP_FILE_FORMAT(csd);
            DUMP_ACCESS_FLAGS(csd);
            LOG_DUMP("         ERASE_BL_ENABLE    = %s", YES_NO(csd->erase_bl_ena));
            DUMP_PROTECT_FLAGS(csd);
            return 0;
        case 1:
            csd2 = (const csd_v2_t *)&resp[1];
            LOG_DUMP("   CSD structure: %d (Version 2.0)", csd2->structure);
            LOG_DUMP("      Size Information:");
            capacity = (((uint64_t)csd2->c_size_hi << 16) + (uint64_t)csd2->c_size_lo + 1) * 0x80000;
            LOG_DUMP("         capacity     = %lluByte (%llu * %uByte)", capacity, capacity / 512, 512);
            LOG_DUMP("         C_SIZE       = %d", (csd2->c_size_hi << 16) + csd2->c_size_lo);
            LOG_DUMP("         SECTOR_SIZE  = %d", csd2->sector_size + 1);
            LOG_DUMP("         READ_BL_LEN  = %d", 1 << csd2->read_bl_len);
            LOG_DUMP("         WRITE_BL_LEN = %d", 1 << csd2->write_bl_len);
            LOG_DUMP("         WP_GRP_SIZE  = %d", csd2->wp_grp_size + 1);
            DUMP_CCC(csd2, text, s, i);
            DUMP_TIMING(csd2);
            DUMP_FILE_FORMAT(csd2);
            DUMP_ACCESS_FLAGS(csd2);
            LOG_DUMP("         ERASE_BL_ENABLE    = %s", YES_NO(csd2->erase_bl_ena));
            DUMP_PROTECT_FLAGS(csd2);
            r = 0;
            break;
        }
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        return sdcDumpMmcCsd(info, resp);
    }
    return r;
}

int sdcGetWpFlags(sdc_t *sdc, const uint32_t *resp)
{
    sdc_info_t *info = &sdc->info;
    const csd_mmc_t *csd_mmc = (const csd_mmc_t *)&resp[1];
    const csd_v1_t *csd = (const csd_v1_t *)&resp[1];
    const csd_v2_t *csd2 = (const csd_v2_t *)&resp[1];

    switch (info->type) {
    default:
        LOG_ERROR("Unknown Card Type");
        return -1;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        if (csd_mmc->perm_write_protect || csd_mmc->tmp_write_protect)
            info->write_protect = 1;
        break;
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        switch (csd->structure) {
        case 0:
            if (csd->perm_write_protect || csd->tmp_write_protect)
                info->write_protect = 1;
            break;
        case 1:
            if (csd2->perm_write_protect || csd2->tmp_write_protect)
                info->write_protect = 1;
            break;
        default:
            LOG_ERROR("Unknown CSD register format %d.", csd->structure);
            return -1;
        }
        break;
    }
    return 0;
}

int sdcGetGeom(sdc_t *sdc, const uint32_t *resp)
{
    sdc_info_t *info;
    const csd_mmc_t *csd_mmc;
    const csd_v1_t *csd;
    const csd_v2_t *csd2;
    uint32_t blk_len;
    uint32_t blocks;
    uint64_t capacity;

    ASSERT(sdc != NULL && resp != NULL);
    info = &sdc->info;
    csd_mmc = (const csd_mmc_t *)&resp[1];
    csd = (const csd_v1_t *)&resp[1];
    csd2 = (const csd_v2_t *)&resp[1];
    switch (info->type) {
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        switch (csd->structure) {
        case 0:
            blk_len = 1 << csd->read_bl_len;
            blocks = CSD_C_SIZE(csd);
            blocks = (blocks + 1) * (1 << (csd->c_size_mult + 2));
            info->blk_size = blk_len;
            info->blk_count = blocks;
            break;
        case 1:
            blk_len = 512;
            info->blk_size = blk_len;
            blocks = ((csd2->c_size_hi << 16) + csd2->c_size_lo + 1) * 1024;
            info->blk_count = blocks;
            break;
        default:
            LOG_ERROR("%s: Unknown CSD register format %d.", __FUNCTION__, csd->structure);
            return -1;
        }
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        if (csd_mmc->structure > 2) {
            LOG_ERROR("%s: Unknown CSD register format %d.", __FUNCTION__, csd_mmc->structure);
            return -1;
        }
        blk_len = 1 << csd_mmc->read_bl_len;
        blocks = CSD_C_SIZE(csd_mmc);
        blocks = (blocks + 1) * (1 << (csd_mmc->c_size_mult + 2));
        info->blk_size = blk_len;
        info->blk_count = blocks;
        break;
    default:
        LOG_ERROR("%s: Unknown Card Type", __FUNCTION__);
        return -1;
    }
    capacity = (uint64_t)blk_len * blocks;
    LOG(0, _SLOG_INFO, "%s: capacity = %lluByte (%u * %uByte)", __FUNCTION__, capacity, blocks, blk_len);
    return 0;
}

int sdcGetSpeed(sdc_t *sdc, const uint32_t *resp)
{
    sdc_info_t *info;
    const csd_v1_t *csd;

    ASSERT(sdc != NULL && resp != NULL);
    info = &sdc->info;
    csd = (const csd_v1_t *)&resp[1];
    info->speed = time_value[csd->tran_speed >> 3] * tran_unit[csd->tran_speed & 7];
    LOG(0, _SLOG_INFO, "%s: Card speed is: %d", __FUNCTION__, info->speed);
    return 0;
}

static int sdcIdentError(sdc_t *sdc, int error)
{
    sdcClockEna(sdc->ext, 0);
    sdcSetPower(sdc->hw.regs, 0);
    return error;
}

static inline void sdcReadCid(sdc_t *sdc, const uint8_t *cid)
{
    sdc_info_t *info = &sdc->info;
    int n = 0;

    switch (info->type) {
    default:
        info->mid = 0xff;
        info->oemid = 0xffff;
        info->name[0] = 0;
        break;
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        info->mid = cid[3];
        info->oemid = cid[2] << 8 | cid[1];
        if (cid[0])
            info->name[n++] = cid[0];
        if (cid[7])
            info->name[n++] = cid[7];
        if (cid[6])
            info->name[n++] = cid[6];
        if (cid[5])
            info->name[n++] = cid[5];
        if (cid[4])
            info->name[n++] = cid[4];
        info->name[n] = 0;
        if (n == 0)
            strcpy(info->name, "SDC");
        info->rev = cid[11];
        info->serial = cid[10] << 24 | cid[9] << 16 | cid[8] << 8 | cid[15];
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        info->mid = cid[3];
        info->oemid = cid[2] << 8 | cid[1];
        if (cid[0])
            info->name[n++] = cid[0];
        if (cid[7])
            info->name[n++] = cid[7];
        if (cid[6])
            info->name[n++] = cid[6];
        if (cid[5])
            info->name[n++] = cid[5];
        if (cid[4])
            info->name[n++] = cid[4];
        if (cid[11])
            info->name[n++] = cid[11];
        info->name[n] = 0;
        if (n == 0)
            strcpy(info->name, "MMC");
        info->rev = cid[10];
        info->serial = cid[9] << 24 | cid[8] << 16 | cid[15] << 8 | cid[14];
        break;
    }
}

static inline void sdcDumpCid(const sdc_info_t *info, const uint8_t *cid)
{
    if (options.level < 5)
        return;
    switch (info->type) {
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        LOG_DUMP("      Manuf. ID:    %02X", cid[3]);
        LOG_DUMP("      OEM ID:       %02X%02X", cid[2], cid[1]);
        LOG_DUMP("      Product Name: %c%c%c%c%c", cid[0], cid[7], cid[6], cid[5], cid[4]);
        LOG_DUMP("      Product Rev.: %d.%d", cid[11] >> 4, cid[11] & 0xf);
        LOG_DUMP("      Product S/N:  %02X%02X%02X%02X", cid[10], cid[9], cid[8], cid[15]);
        LOG_DUMP("      Manuf. Date:  %d/%d", cid[13] & 0xf, ((cid[14] & 0xf) | (cid[13] >> 4)) + 2000);
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        LOG_DUMP("      Manuf. ID:    %02X", cid[3]);
        LOG_DUMP("      OEM ID:       %02X%02X", cid[2], cid[1]);
        LOG_DUMP("      Product Name: %c%c%c%c%c%c", cid[0], cid[7], cid[6], cid[5], cid[4], cid[11]);
        LOG_DUMP("      Product Rev.: %d.%d", cid[10] >> 4, cid[10] & 0xf);
        LOG_DUMP("      Product S/N:  %02X%02X%02X%02X", cid[9], cid[8], cid[15], cid[14]);
        LOG_DUMP("      Manuf. Date:  %d/%d\n", cid[13] >> 4, (cid[13] & 0xf) + 1997);
        break;
    default:
        LOG(2, _SLOG_NOTICE, "      Unknown Card Type");
        break;
    }
}


static inline void sdcSetTimeout(uint32_t *reg, uint32_t *timeout, uint32_t limit)
{
    if (*timeout > limit)
        *reg = *timeout = limit;
    else
        *reg = *timeout;
}

static inline void sdcGetTimeouts(sdc_t *sdc, const uint32_t *resp, uint32_t freq)
{
    sdc_info_t *info;
    const csd_v1_t *csd;
    float taac;
    float nsac;
    uint32_t r2w;
    uint32_t limit;
    uint32_t total;
    uint32_t timeout;
    uint32_t rd;
    uint32_t wr;

    ASSERT(sdc != NULL && resp != NULL);
    info = &sdc->info;
    csd = (const csd_v1_t *)&resp[1];
    taac = (float)time_value[csd->taac >> 3] * (float)taac_unit[csd->taac & 7];
    nsac = 1e9 / (float)freq * (float)csd->nsac;
    r2w = 1 << csd->r2w_factor;
    LOG(0, _SLOG_INFO, "%s: TAAC=%s*%s=%fns NSAC=%d=%fns R2W_FACTOR=%d", __FUNCTION__, time_value_str[csd->taac >> 3],
        taac_unit_str[csd->taac & 7], taac, csd->nsac, nsac, r2w);
    total = taac + nsac + 0.5;
    timeout = total;
    if (info->type == SDC_CARD_SD || info->type == SDC_CARD_SDHC)
        if (timeout > 100000000)
            timeout = 100000000;
    rd = timeout / 16000000 + 10;
    limit = 255;
    sdcSetTimeout(&sdc->hw.rd_timeout, &rd, limit);
    wr = rd * r2w;
    sdcSetTimeout(&sdc->hw.wr_timeout, &wr, limit);
    LOG(0, _SLOG_INFO, "%s: timeouts set: rd:%dms wr:%dms", __FUNCTION__, rd * 16, wr * 16);
}

static inline int sdcGetExtMmcCsd(sdc_t *sdc)
{
    sdc_info_t *info;
    dx_t *dx;
    sdc_cmd_t cmd;
    uint8_t ext[512];
    uint64_t capacity;
    int wait = 0;

    ASSERT(sdc != NULL);
    info = &sdc->info;
    dx = &sdc->dx;
    LOG(2, _SLOG_DEBUG1, "%s: Read extended CSD register.", __FUNCTION__);
    dx_from_VA(dx, ext, sizeof(ext));
    dx->dma = 0;
    sdcInitCrStruct(0x108, &cmd);
    cmd.dlen = 1;
    sdcSetLevel(sdc->hw.regs, sizeof(ext));
    do {
        if (sdcSendCmdHw(sdc, &cmd, 1) == 0)
            break;
        delay(5);
        wait += 5;
    } while (wait <= 999);
    if (wait > 999) {
        LOG_ERROR("%s: timeout reading Extended CSD register\n", __FUNCTION__);
        return -1;
    }
    LOG(0, _SLOG_INFO, "%s: need %dms for reading Extended CSD register\n", __FUNCTION__, wait);
    if (sdcTxfDataMrHw(sdc, dx, 0) != 0) {
        LOG_ERROR("%s: error reading data", __FUNCTION__);
        return -1;
    }
    if (sdc_await_state(sdc, SDC_TRAN, 5000) != 0)
        return -1;
    if (ext[194] > 2 || ext[192] > 2) {
        LOG_ERROR("%s: Unknown EXT_CSD register format: CSD_STRUCTURE:%d EXT_CSD_REV:%d", __FUNCTION__, ext[194],
                  ext[192]);
        return -1;
    }
    info->blk_size = 512;
    info->blk_count = *(uint32_t *)&ext[212];
    LOG(0, _SLOG_INFO, "%s: Recalculated Capacity/Speed Information for MMC_HC:", __FUNCTION__);
    capacity = (uint64_t)info->blk_count * info->blk_size;
    LOG(0, _SLOG_INFO, "%s: capacity = %lluByte (%u * %uByte)", __FUNCTION__, capacity, info->blk_count,
        info->blk_size);
    info->speed = 26000000;
    LOG(0, _SLOG_INFO, "%s: Card speed is: %d", __FUNCTION__, info->speed);
    sdcSetFreq(sdc->ext, info->speed, options.clock, sdc->ext->multi_write, NULL);
    return 0;
}

int sdcIdentification(sdc_t *sdc)
{
    sdc_info_t *info;
    sdc_cmd_t cmd;
    unsigned freq;
    int i;

    ASSERT(sdc != NULL);
    info = &sdc->info;
    info->rca = 0;
    LOG_DUMP("** Card Identification Process");
    sdcInitHw(sdc->hw.regs);
    sdcSetFreq(sdc->ext, 200000, options.clock, sdc->ext->multi_write, NULL);
    sdcSetPower(sdc->hw.regs, 1);
    delay(10);
    sdcClockEna(sdc->ext, 1);
    delay(90);
    info->type = SDC_CARD_UNKNOWN;
    sdcInitCrStruct(0, &cmd);
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -1);
    delay(100);
    info->state = SDC_IDLE;
    sdcInitCrStruct(8, &cmd);
    cmd.arg.v = 0x1aa;
    if (sdcSendCmdHw(sdc, &cmd, 1) == 0) {
        LOG(0, _SLOG_INFO, "%s: Ver 2.00 comliant SDC detected: try to initialize...", __FUNCTION__);
        info->type = SDC_CARD_5;
    } else {
        sdcInitCrStruct(55, &cmd);
        if (sdcSendCmdHw(sdc, &cmd, 1) == 0) {
            LOG(0, _SLOG_INFO, "%s: SDC detected: try to initialize...", __FUNCTION__);
            info->type = SDC_CARD_SD;
        } else {
            LOG(0, _SLOG_INFO, "%s: MMC detected: try to initialize...", __FUNCTION__);
            info->type = SDC_CARD_MMC;
        }
    }
    sdcInitCrStruct(0, &cmd);
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -1);
    switch (info->type) {
    case SDC_CARD_5:
        sdcInitCrStruct(8, &cmd);
        cmd.arg.v = 0x1aa;
        if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
            return sdcIdentError(sdc, -2);
        sdcInitCrStruct(0x3729, &cmd);
        cmd.arg.v = 0x40300000;
        for (i = 0; i < 80; i++) {
            if (sdcSendACmdHw(sdc, 0, &cmd) != 0)
                return sdcIdentError(sdc, -3);
            if (i == 0 && sdcCheckOcr(sdc, cmd.resp[1]) != 0)
                return sdcIdentError(sdc, -4);
            if (cmd.resp[1] & 0x80000000)
                break;
            delay(25);
        }
        if (i >= 80) {
            LOG_ERROR("%s: Timeout while waiting for card power up finished!", __FUNCTION__);
            return sdcIdentError(sdc, -5);
        }
        if (cmd.resp[1] >> 30 & 1) {
            LOG(0, _SLOG_INFO, "%s: SDC is a HC card.", __FUNCTION__);
            info->type = SDC_CARD_SDHC;
        } else {
            LOG(0, _SLOG_INFO, "%s: SDC is not a HC card.", __FUNCTION__);
            info->type = SDC_CARD_SD;
        }
        break;
    case SDC_CARD_SD:
        sdcInitCrStruct(0x3729, &cmd);
        cmd.arg.v = 0x80300000;
        for (i = 0; i < 80; i++) {
            if (sdcSendACmdHw(sdc, 0, &cmd) != 0)
                return sdcIdentError(sdc, -3);
            if (i == 0 && sdcCheckOcr(sdc, cmd.resp[1]) != 0)
                return sdcIdentError(sdc, -4);
            if (cmd.resp[1] & 0x80000000)
                break;
            delay(25);
        }
        if (i >= 80) {
            LOG_ERROR("%s: Timeout while waiting for card power up finished!", __FUNCTION__);
            return sdcIdentError(sdc, -5);
        }
        break;
    case SDC_CARD_MMC:
        sdcInitCrStruct(1, &cmd);
        cmd.arg.v = 0xc0300000;
        for (i = 0; i < 80; i++) {
            if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
                return sdcIdentError(sdc, -3);
            if (i == 0 && sdcCheckOcr(sdc, cmd.resp[1]) != 0)
                return sdcIdentError(sdc, -4);
            if (cmd.resp[1] & 0x80000000)
                break;
            delay(25);
        }
        if (i >= 80) {
            LOG_ERROR("%s: Timeout while waiting for card power up finished!", __FUNCTION__);
            return sdcIdentError(sdc, -5);
        }
        if (cmd.resp[1] >> 30 & 1) {
            LOG(0, _SLOG_INFO, "%s: MMC is a HC card.", __FUNCTION__);
            info->type = SDC_CARD_6;
        } else
            LOG(0, _SLOG_INFO, "%s: MMC is not a HC card.", __FUNCTION__);
        break;
    default:
        LOG_ERROR("%s: unknown card type", __FUNCTION__);
        return sdcIdentError(sdc, -7);
    }
    info->state = SDC_READY;
    sdcInitCrStruct(2, &cmd);
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -8);
    info->state = SDC_IDENT;
    sdcDumpCid(info, (const uint8_t *)&cmd.resp[1]);
    sdcReadCid(sdc, (const uint8_t *)&cmd.resp[1]);
    switch (info->type) {
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        info->rca = 1;
        sdcInitCrStruct(3, &cmd);
        cmd.arg.s.rca = info->rca;
        if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
            return sdcIdentError(sdc, -9);
        info->rca = ((const uint16_t *)&cmd.resp[1])[1];
        LOG_DUMP("New RCA = 0x%04X", info->rca);
        if (sdcGetState(sdc) != 0)
            return sdcIdentError(sdc, -10);
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        info->rca = 1;
        sdcInitCrStruct(3, &cmd);
        cmd.arg.s.rca = info->rca;
        if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
            return sdcIdentError(sdc, -9);
        LOG_DUMP("New RCA = 0x%04X", info->rca);
        if (sdcGetState(sdc) != 0)
            return sdcIdentError(sdc, -10);
        break;
    }
    sdcInitCrStruct(9, &cmd);
    cmd.arg.s.rca = info->rca;
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -11);
    sdcDumpCsd(info, cmd.resp);
    if (sdcGetGeom(sdc, cmd.resp) != 0)
        return sdcIdentError(sdc, -12);
    sdcGetSpeed(sdc, cmd.resp);
    info->write_protect = 0;
    if (sdcWriteProtect(sdc->hw.regs))
        info->write_protect = 1;
    sdcSetFreq(sdc->ext, info->speed, options.clock, sdc->ext->multi_write, &freq);
    sdcGetTimeouts(sdc, cmd.resp, freq);
    if (sdcGetState(sdc) != 0)
        return sdcIdentError(sdc, -10);
    sdcInitCrStruct(7, &cmd);
    cmd.arg.s.rca = info->rca;
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -13);
    if (sdcGetState(sdc) != 0)
        return sdcIdentError(sdc, -10);
    info->blk_count *= info->blk_size / 512;
    info->blk_size = 512;
    sdcInitCrStruct(16, &cmd);
    cmd.arg.v = info->blk_size;
    if (sdcSendCmdHw(sdc, &cmd, 0) != 0)
        return sdcIdentError(sdc, -14);
    if (sdcGetState(sdc) != 0)
        return sdcIdentError(sdc, -10);
    switch (info->type) {
    case SDC_CARD_SD:
    case SDC_CARD_SDHC:
        sdcInitCrStruct(0x3706, &cmd);
        cmd.arg.v = 2;
        if (sdcSendACmdHw(sdc, info->rca, &cmd) != 0)
            return sdcIdentError(sdc, -15);
        sdcSetDataBitWidth(sdc->hw.regs, 1);
        break;
    case SDC_CARD_MMC:
    case SDC_CARD_6:
        sdcInitCrStruct(6, &cmd);
        cmd.arg.v = 0;
        if (sdcSendCmdHw(sdc, &cmd, 1) == 0) {
            LOG(0, _SLOG_INFO, "%s: MMCplus/mobile detected: set bus width 4", __FUNCTION__);
            sdcInitCrStruct(6, &cmd);
            cmd.arg.v = 0x3b70100;
            if (sdcSendCmdHw(sdc, &cmd, 1) == 0)
                sdcSetDataBitWidth(sdc->hw.regs, 1);
            else {
                LOG(0, _SLOG_INFO, "%s: MMCplus/mobile does not support 4 bit data bus width", __FUNCTION__);
                sdcSetDataBitWidth(sdc->hw.regs, 0);
            }
        } else
            sdcSetDataBitWidth(sdc->hw.regs, 0);
        break;
    }
    if (sdc_await_state(sdc, SDC_TRAN, 5000) != 0)
        return sdcIdentError(sdc, -16);
    if (info->type == SDC_CARD_6 && sdcGetExtMmcCsd(sdc) != 0)
        return sdcIdentError(sdc, -17);
    return 0;
}

const char *sdcErrorStr(int error)
{
    if (error < -17 || error > 0)
        error = -18;
    return init_error_str[-error];
}

int sdcSelectDeselect(sdc_t *sdc)
{
    sdc_info_t *info;
    sdc_cmd_t cmd;
    int r;

    ASSERT(sdc != NULL);
    info = &sdc->info;
    sdcInitCrStruct(7, &cmd);
    cmd.arg.s.rca = info->rca;
    if ((r = sdcSendCmdHw(sdc, &cmd, 0)) != 0)
        return r;
    return sdcGetState(sdc);
}
