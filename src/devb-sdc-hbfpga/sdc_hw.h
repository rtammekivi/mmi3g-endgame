#ifndef SDC_HW_H
#define SDC_HW_H

#include <stdint.h>
#include <sys/siginfo.h>

typedef union {
    uint32_t v;
    struct {
        uint32_t clk_on : 1;
        uint32_t bus_wide : 1;
        uint32_t dt_read : 1;
        uint32_t crc_en : 1;
        uint32_t dt_run : 1;
        uint32_t resp_rst : 1;
        uint32_t fifo_rst : 1;
        uint32_t rst : 1;
        uint32_t cmd_start : 1;
        uint32_t : 1;
        uint32_t bus4 : 1;
        uint32_t : 1;
        uint32_t clk_direct : 1;
        uint32_t clk_ena : 1;
        uint32_t : 18;
    } b;
} sdc_ctrl_t;

typedef union {
    uint32_t v;
    struct {
        uint32_t busy : 1;
        uint32_t error : 1;
        uint32_t fifo_empty : 1;
        uint32_t fifo_full : 1;
        uint32_t level_low : 1;
        uint32_t level_high : 1;
        uint32_t crc_fail : 1;
        uint32_t timeout : 1;
        uint32_t resp_empty : 1;
        uint32_t resp_full : 1;
        uint32_t cmd_empty : 1;
        uint32_t cmd_full : 1;
        uint32_t : 1;
        uint32_t crx_busy : 1;
        uint32_t dx_busy : 1;
        uint32_t dt_run : 1;
        uint32_t : 16;
    } b;
} sdc_stat_t;

typedef union {
    uint32_t v;
    struct {
        uint32_t cmd_rdy : 1;
        uint32_t : 3;
        uint32_t level_low : 1;
        uint32_t level_high : 1;
        uint32_t : 26;
    } b;
} sdc_ien_t;

typedef union {
    uint32_t v;
    struct {
        uint32_t cmd_rdy : 1;
        uint32_t error_data_access : 1;
        uint32_t : 1;
        uint32_t crc_fail_data : 1;
        uint32_t crctok_fail : 1;
        uint32_t crc_fail_resp : 1;
        uint32_t torty_int : 1;
        uint32_t : 1;
        uint32_t sdio_int : 1;
        uint32_t timeout_ncr : 1;
        uint32_t timeout_nac : 1;
        uint32_t timeout_busy_data : 1;
        uint32_t timeout_busy_cr : 1;
        uint32_t resp_frame_err : 1;
        uint32_t data_frame_err : 1;
        uint32_t dt_rdy : 1;
        uint32_t : 1;
        uint32_t fifo_empty : 1;
        uint32_t fifo_full : 1;
        uint32_t level_low : 1;
        uint32_t level_high : 1;
        uint32_t : 11;
    } b;
} sdc_flag_t;

typedef union {
    uint32_t v;
    struct {
        uint32_t on : 1;
        uint32_t vsel : 2;
        uint32_t : 2;
        uint32_t ins_irqen : 1;
        uint32_t : 1;
        uint32_t ins_flag : 1;
        uint32_t : 4;
        uint32_t locked : 1;
        uint32_t ins : 1;
        uint32_t : 18;
    } b;
} sdc_ifcs_t;

typedef volatile struct {
    uint32_t fifo;
    uint32_t cmd;
    uint32_t resp;
    uint32_t cmd_type;
    sdc_ctrl_t ctrl;
    sdc_stat_t stat;
    sdc_ien_t ien;
    sdc_flag_t flag;
    uint8_t clkdiv;
    uint8_t timeout_ncr;
    uint8_t reserved22[2];
    uint8_t timeout_busy;
    uint8_t timeout_nac;
    uint8_t reserved26[2];
    sdc_ifcs_t ifcs;
    uint32_t dlen;
    uint32_t level;
    uint32_t reserved34[2];
    uint32_t version;
    uint32_t reserved40[5];
    uint32_t blklen;
} sdc_regs_t;

typedef struct {
    uint32_t reserved00[12];
    struct sigevent event;
    uint32_t reserved40[11];
    int reinit;
} sdc_ext_t;

typedef struct {
    int index;
    union {
        uint32_t v;
        struct {
            uint16_t stuff;
            uint16_t rca;
        } s;
    } arg;
    uint32_t resp[5];
    int type;
    int resp_type;
    uint32_t dlen;
} sdc_cmd_t;

typedef struct {
    sdc_regs_t *regs;
    uint32_t reserved04[2];
    sdc_ext_t *ext;
    uint32_t reserved10[18];
    int dma_window;
    uint32_t reserved5c[3];
    int clk_direct;
} sdc_t;

void sdcDumpRegs(const char *name, sdc_regs_t *regs);
void sdcDelay(int ms);
char *sdcFlagStr(sdc_regs_t *regs, char *s, int size);
char *sdcStatStr(sdc_regs_t *regs, char *s, int size);
char *sdcIfcsStr(sdc_regs_t *regs, char *s, int size);
int sdcSetLevel(sdc_regs_t *regs, uint32_t level);
int sdcSetDlen(sdc_regs_t *regs, uint32_t dlen);
uint32_t sdcSwap32(uint32_t v);
int sdcRegsSize(void);
const char *sdcVersion(sdc_regs_t *regs);
int sdcInitHw(sdc_regs_t *regs);
uint32_t sdcGetDmaWindowSize(sdc_t *sdc);
int sdcWriteProtect(sdc_regs_t *regs);
void sdcClockEna(sdc_t *sdc, int ena);
int sdcCardPresent(sdc_t *sdc, int slot, uint32_t *changed);
int sdcCardDetect(sdc_regs_t *regs);
void sdcCardDetect_Disable(sdc_regs_t *regs);
void sdcCardDetect_Enable(sdc_regs_t *regs);
int sdcCmdRdy(sdc_regs_t *regs);
void sdcCmdRdy_Disable(sdc_regs_t *regs);
void sdcCmdRdy_Enable(sdc_regs_t *regs);
int sdcLevelLow(sdc_regs_t *regs);
void sdcLevelLow_Disable(sdc_regs_t *regs);
void sdcLevelLow_Enable(sdc_regs_t *regs);
int sdcLevelHigh(sdc_regs_t *regs);
void sdcLevelHigh_Disable(sdc_regs_t *regs);
void sdcLevelHigh_Enable(sdc_regs_t *regs);
int sdcSetPower(sdc_regs_t *regs, int on);
int sdcSetFreq(sdc_t *sdc, unsigned freq, unsigned clock, int flags, unsigned *actual);
void sdcDumpCmd(const sdc_cmd_t *cmd);
int sdcFlagErr(sdc_regs_t *regs);
void sdcReinitCard(sdc_t *sdc);
int sdcSendCmdHw(sdc_t *sdc, sdc_cmd_t *cmd, int quiet);
int sdcSendACmdHw(sdc_t *sdc, uint16_t rca, sdc_cmd_t *cmd);
int sdcSetDataBitWidth(sdc_regs_t *regs, uint8_t wide);

#endif
