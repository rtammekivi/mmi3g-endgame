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

struct gt_rm_value {
    unsigned int value;
    int x4;
    int x8;
};

int gt_rm_get(int client, int handle, int op, void *out) __asm__("FUN_0815b5a0");

int gt_rm_get_value(gt_rm_dev *d, unsigned int *value) __asm__("FUN_08228840");
int gt_rm_get_value(gt_rm_dev *d, unsigned int *value)
{
    gt_rm_value v = { 0 };
    if (gt_rm_get(d->rm.client, 0x10000000, 21, &v))
        return 0x8000000a;
    *value = v.value;
    return 0;
}
