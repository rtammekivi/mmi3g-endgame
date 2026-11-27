/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hc_Dev;
struct hc_DevVt {
    void *v[19];
    int (*lock)(hc_Dev *d, int type, unsigned char **buf, unsigned *size);
    int (*unlock)(hc_Dev *d, int type);
};
struct hc_Dev {
    hc_DevVt *vt;
};

struct hc_Acc;
struct hc_AccVt {
    void *v[9];
    int (*alloc)(hc_Acc *a);
};

struct hc_Acc {
    hc_AccVt *vt;
    char pad04[48 - 4];
    unsigned char *pic_buf;
    unsigned pic_off;
    unsigned pic_size;
    unsigned char *mb_buf;
    unsigned mb_off;
    unsigned mb_size;
    char pad48[84 - 72];
    unsigned char *res_buf;
    unsigned res_off;
    unsigned res_size;
    unsigned char *dbk_buf;
    unsigned dbk_off;
    unsigned dbk_size;
    char pad6c[124 - 108];
    hc_Dev *dev;
};

static inline bool hc_failed(int r)
{
    return r < 0;
}

int hc_acc_lock(hc_Acc *a, void **pic, void **mb, void **res, void **dbk) __asm__("FUN_0824df00");
int hc_acc_lock(hc_Acc *a, void **pic, void **mb, void **res, void **dbk)
{
    int r = 0;

    if (!(a->pic_size - a->pic_off > 0x35f && a->mb_size - a->mb_off > 31 &&
          a->res_size - a->res_off > 0x32f))
        a->vt->alloc(a);
    if (a->mb_size == 0) {
        r = a->dev->vt->lock(a->dev, 5, &a->pic_buf, &a->pic_size);
        if (hc_failed(r))
            goto fail;
        r = a->dev->vt->lock(a->dev, 1, &a->mb_buf, &a->mb_size);
        if (hc_failed(r))
            goto fail;
        r = a->dev->vt->lock(a->dev, 2, &a->res_buf, &a->res_size);
        if (hc_failed(r))
            goto fail;
        r = a->dev->vt->lock(a->dev, 7, &a->dbk_buf, &a->dbk_size);
        if (hc_failed(r))
            goto fail;
    }
    *pic = a->pic_buf + a->pic_off;
    *mb = a->mb_buf + a->mb_off;
    *res = a->res_buf + a->res_off;
    *dbk = a->dbk_buf + a->dbk_off;
    return r;

fail:
    if (a->pic_size) {
        a->pic_size = 0;
        a->dev->vt->unlock(a->dev, 5);
    }
    if (a->mb_size) {
        a->mb_size = 0;
        a->dev->vt->unlock(a->dev, 1);
    }
    if (a->res_size) {
        a->res_size = 0;
        a->dev->vt->unlock(a->dev, 2);
    }
    if (a->dbk_size) {
        a->dbk_size = 0;
        a->dev->vt->unlock(a->dev, 7);
    }
    return r;
}
