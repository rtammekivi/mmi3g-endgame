/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gt_rm_handle {
    int x0;
    int x4;
    int client;
};

struct gt_rm_dev {
    char pad[64];
    gt_rm_handle rm;
};

struct gt_rm_reg {
    int a;
    int b;
    int addr;
    unsigned int value;
    int c;
    int size;
};

int gt_rm_control(int client, int handle, int op, void *msg) __asm__("FUN_0815b940");

int gt_rm_reg_write(gt_rm_dev *d, int a, int b, int c, int addr, int size, unsigned int value) __asm__("FUN_08227b80");
int gt_rm_reg_write(gt_rm_dev *d, int a, int b, int c, int addr, int size, unsigned int value)
{
    gt_rm_reg r;
    r.a = a;
    r.b = b;
    r.addr = addr;
    r.value = value;
    r.c = c;
    r.size = size;
    if (gt_rm_control(d->rm.client, 0x10000000, 12, &r))
        return 0x8000000a;
    return 0;
}
