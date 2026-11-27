#include "hbfacb.h"

unsigned char fpga_get_modulrev(hbfacb_regs_t *regs, unsigned char idx)
{
    signed char rev;

    regs->modrev = idx;
    rev = regs->modrev;
    if (rev < 0) {
        ado_error("HBFACB: error getting FPGA Revision Idx 0x%x returns %d", idx, rev);
        rev = 0;
    }
    return rev;
}

int fpga_show_modulversion(hbfacb_regs_t *regs)
{
    int rev = fpga_get_modulrev(regs, 0);
    int year = fpga_get_modulrev(regs, 2);
    int week = fpga_get_modulrev(regs, 4);
    int sub = fpga_get_modulrev(regs, 5);

    ado_error("HBFACB: FPGA revision %x/20%02x KW%02x rev %x", year, week, sub, rev);
    return 0;
}
