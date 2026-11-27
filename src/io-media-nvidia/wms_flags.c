/* asmtree-cflags: -gcc=2.95 -O2 */
struct wms_attr {
    const char *name;
    const char *desc;
    int offset;
    const void *type;
    int flags;
};

struct wms_attrs {
    struct wms_attr a[16];
};

struct wms_priv {
    int fd;
    char path[0x800];
    int quit;
    struct { int x[2]; } mutex;
    int tid;
    int state;
    int connected;
    int mode;
    int pad820[2];
    int info[3];
    int flags;
    int attr838;
    int attr83c;
    char pad840[0x868 - 0x840];
    struct wms_attr *attrs;
    int pad86c;
};

struct wms {
    int type;
    char *name;
    int pad[2];
    struct wms_priv *priv;
    int pad2[2];
};

int wms_get_flags(struct wms *h) __asm__("FUN_08089560");
int wms_one(struct wms *h) __asm__("FUN_08089580");

int wms_get_flags(struct wms *h)
{
    return h->priv->flags;
}

int wms_one(struct wms *h)
{
    return 1;
}
