/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoLog=0x080453f0 */
struct wms_setting {
    int id;
    int value;
};

struct wms_attr {
    const char *name;
    const char *desc;
    void *value;
    const int *range;
    unsigned flags;
};

struct wms_dev {
    int fd;
    char pad[0x840 - 4];
    int repeat;
    int shuffle;
    int scan;
    int eq;
    char pad2[0x858 - 0x850];
    long long pos;
    long long len;
    struct wms_attr *res;
};

struct wms_filter {
    int type;
    char pad[12];
    struct wms_dev *dev;
};

extern const char msg_pos_err[] __asm__("s_082a2b90");
extern const char msg_set_err[] __asm__("s_082a2bc4");

void AoLog(int level, const char *fmt, ...);
int wms_dcmd(void *fd, int dcmd, void *data, int size) __asm__("FUN_08088b60");

void *FUN_08089ba0(struct wms_filter *f)
{
    struct wms_setting s;
    int tp[2];
    int type;

    if (f == 0 || (type = f->type) != 2)
        goto fail;
    s.id = 1;
    s.value = 0;
    if (f->dev->fd > 0) {
        if (wms_dcmd(f->dev, 0x4008056e, tp, 8) == 0) {
            f->dev->len = tp[0];
            f->dev->pos = tp[1];
        } else
            AoLog(type, msg_pos_err);
        if (wms_dcmd(f->dev, 0xc0080579, &s, 8) == 0)
            f->dev->repeat = s.value;
        else
            AoLog(2, msg_set_err);
        s.value = 0;
        s.id = 2;
        if (wms_dcmd(f->dev, 0xc0080579, &s, 8) == 0)
            f->dev->shuffle = s.value;
        else
            AoLog(2, msg_set_err);
        s.id = 3;
        s.value = 0;
        if (wms_dcmd(f->dev, 0xc0080579, &s, 8) == 0)
            f->dev->scan = s.value;
        else
            AoLog(2, msg_set_err);
        s.id = 4;
        s.value = 0;
        if (wms_dcmd(f->dev, 0xc0080579, &s, 8) == 0)
            f->dev->eq = s.value;
        else
            AoLog(2, msg_set_err);
    }
    return f->dev->res;
fail:
    return 0;
}
