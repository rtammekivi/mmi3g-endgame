/* asmtree-cflags: -gcc=2.95 -O2 */
struct wms_dev {
    int fd;
    char pad[0x850 - 4];
    void (*notify)(void);
};

struct wms_filter {
    char pad[16];
    struct wms_dev *dev;
};

int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

void wms_notify(struct wms_filter *f) __asm__("FUN_08088dc0");
int wms_cmd_50e(void *dev) __asm__("FUN_08088de0");
int wms_cmd_50f(void *dev) __asm__("FUN_08088e20");
int wms_cmd_517(void *dev) __asm__("FUN_08088e60");
int wms_cmd_518(void *dev) __asm__("FUN_08088ea0");

void wms_notify(struct wms_filter *f)
{
    if (f->dev->notify)
        f->dev->notify();
}

int wms_cmd_50e(void *dev)
{
    return wms_dcmd(dev, 0x50e, 0, 0);
}

int wms_cmd_50f(void *dev)
{
    return wms_dcmd(dev, 0x50f, 0, 0);
}

int wms_cmd_517(void *dev)
{
    return wms_dcmd(dev, 0x517, 0, 0);
}

int wms_cmd_518(void *dev)
{
    return wms_dcmd(dev, 0x518, 0, 0);
}
