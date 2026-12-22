#ifndef SDC_CARD_H
#define SDC_CARD_H

#include <stdint.h>
#include "sdc_hw.h"

typedef struct {
    uint16_t index;
    sdc_cmd_type_t type;
    int cmd_class;
    sdc_resp_type_t resp_type;
    const char *name;
} sdc_cmd_info_t;

uint32_t sdc_size(sdc_t *sdc);
uint32_t sdc_blk_size(sdc_t *sdc);
const char *sdc_vend_id(sdc_t *sdc);
char *sdc_prod_rev(sdc_t *sdc);
int sdc_vend_spc(sdc_t *sdc);
int sdc_await_state(sdc_t *sdc, sdc_state_t state, int timeout);
int sdc_txf_mr(sdc_t *sdc, uint32_t blkno, uint32_t blkcnt, int write);
int sdcInitCrStruct(uint16_t index, sdc_cmd_t *cmd);
int sdcGetState(sdc_t *sdc);
int sdcCheckOcr(sdc_t *sdc, uint32_t ocr);
int sdcDumpCsd(const sdc_info_t *info, const uint32_t *resp);
int sdcGetWpFlags(sdc_t *sdc, const uint32_t *resp);
int sdcGetGeom(sdc_t *sdc, const uint32_t *resp);
int sdcGetSpeed(sdc_t *sdc, const uint32_t *resp);
int sdcIdentification(sdc_t *sdc);
const char *sdcErrorStr(int error);
int sdcSelectDeselect(sdc_t *sdc);

#endif
