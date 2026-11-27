/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: strcmp=0x08045a50 strlen=0x08045d20 strcpy=0x08044fb8 */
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

extern const struct wms_attr wms_attrs[] __asm__("d_082a27a0");
extern const char s_path[] __asm__("s_082a295c");
extern const char s_next[] __asm__("s_082a2a2c");
extern const char s_prev[] __asm__("s_082a2a10");
extern const char s_scan_fwd[] __asm__("s_082a29ec");
extern const char s_scan_rwd[] __asm__("s_082a29c8");
extern const char s_next_group[] __asm__("s_082a29a0");
extern const char s_prev_group[] __asm__("s_082a297c");
extern const char s_eq[] __asm__("s_082a2908");
extern const char s_repeat[] __asm__("s_082a28fc");
extern const char s_shuffle[] __asm__("s_082a28ec");
extern const char s_scan[] __asm__("s_082a28e0");

int strcmp(const char *a, const char *b);
unsigned strlen(const char *s);
char *strcpy(char *d, const char *s);
int wms_set_setting(struct wms_filter *f, struct wms_setting *s) __asm__("FUN_08088d20");
int wms_cmd_50e(void *dev) __asm__("FUN_08088de0");
int wms_cmd_50f(void *dev) __asm__("FUN_08088e20");
int wms_cmd_517(void *dev) __asm__("FUN_08088e60");
int wms_cmd_518(void *dev) __asm__("FUN_08088ea0");
int wms_cmd_510(struct wms_filter *f, int a, int b) __asm__("FUN_080895a0");
int wms_cmd_511(struct wms_filter *f, int a, int b) __asm__("FUN_08089660");

int FUN_08089d40(struct wms_filter *f, const char *name, void *value)
{
    struct wms_setting eq;
    struct wms_setting rep;
    struct wms_setting shuf;
    struct wms_setting scan;
    unsigned i;
    int v;
    const int *r;
    struct wms_attr *res;

    if (name == 0 || f == 0 || f->type != 2)
        goto fail;
    res = f->dev->res;
    for (i = 0; i < 15; i++) {
        if (strcmp(wms_attrs[i].name, name) != 0 || !(wms_attrs[i].flags & 0x20000000))
            continue;
        if (strcmp(s_path, name) == 0 && f->dev->fd != -1)
            return 22;
        if (strcmp(s_next, name) == 0)
            return wms_cmd_50e(f->dev);
        if (strcmp(s_prev, name) == 0)
            return wms_cmd_50f(f->dev);
        if (strcmp(s_scan_fwd, name) == 0)
            return wms_cmd_510(f, 0, 0);
        if (strcmp(s_scan_rwd, name) == 0)
            return wms_cmd_511(f, 0, 0);
        if (strcmp(s_next_group, name) == 0)
            return wms_cmd_517(f->dev);
        if (strcmp(s_prev_group, name) == 0)
            return wms_cmd_518(f->dev);
        if (strcmp(s_eq, name) == 0) {
            eq.id = 1;
            eq.value = *(int *)value;
            if (wms_set_setting(f, &eq))
                return 22;
        }
        if (strcmp(s_repeat, name) == 0) {
            rep.id = 2;
            rep.value = *(int *)value;
            if (wms_set_setting(f, &rep))
                return 22;
        }
        if (strcmp(s_shuffle, name) == 0) {
            shuf.id = 3;
            shuf.value = *(int *)value;
            if (wms_set_setting(f, &shuf))
                return 22;
        }
        if (strcmp(s_scan, name) == 0) {
            scan.id = 4;
            scan.value = *(int *)value;
            if (wms_set_setting(f, &scan))
                return 22;
        }
        switch (wms_attrs[i].flags & 0xff) {
        case 1:
            r = wms_attrs[i].range;
            v = *(int *)value;
            if (v < r[0])
                v = r[0];
            if (v > r[1])
                v = r[1];
            *(int *)res[i].value = v;
            break;
        case 4:
            if (strlen(value) > 0x7ff)
                goto fail;
            strcpy(res[i].value, value);
            break;
        }
        return 0;
    }
fail:
    return 22;
}
