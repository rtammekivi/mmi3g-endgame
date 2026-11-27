/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gt_rm_dev;

int gt_rm_reg_read(gt_rm_dev *d, int a, int b, int c, int addr, int size, unsigned int *value) __asm__("FUN_08227b20");
int gt_rm_reg_write(gt_rm_dev *d, int a, int b, int c, int addr, int size, unsigned int value) __asm__("FUN_08227b80");

int gt_rm_read8(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int *value) __asm__("FUN_08227a20");
int gt_rm_read8(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int *value)
{
    return gt_rm_reg_read(d, a, b, c, addr, 1, value);
}

int gt_rm_write8(gt_rm_dev *d, int a, int b, int c, int addr, unsigned char value) __asm__("FUN_08227a60");
int gt_rm_write8(gt_rm_dev *d, int a, int b, int c, int addr, unsigned char value)
{
    return gt_rm_reg_write(d, a, b, c, addr, 1, value);
}

int gt_rm_read32(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int *value) __asm__("FUN_08227aa0");
int gt_rm_read32(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int *value)
{
    return gt_rm_reg_read(d, a, b, c, addr, 4, value);
}

int gt_rm_write32(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int value) __asm__("FUN_08227ae0");
int gt_rm_write32(gt_rm_dev *d, int a, int b, int c, int addr, unsigned int value)
{
    return gt_rm_reg_write(d, a, b, c, addr, 4, value);
}
