/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sml_info {
    unsigned char kind;
    char pad1[3];
    const char *name;
    const char *uri;
};

struct sml_cfg {
    unsigned char mode;
    unsigned char seq;
    char pad2[2];
    unsigned int maxObj;
    struct sml_info *info;
    char pad0c[0x14 - 0x0c];
    unsigned char b20;
    unsigned char b21;
};

struct sml_dbItem {
    const char *uri;
    void *x04;
    const char *db;
    void *x0c;
    void *x10;
    void *x14;
    void *x18;
    void *x1c;
    unsigned int id;
    char filter[56 - 0x24];
};

struct sml_dbs {
    unsigned char n;
    char pad1[3];
    struct sml_dbItem item[1];
};

struct sml_blob {
    void *data;
    unsigned short len;
};

struct sml_tgt {
    void *link[2];
    const char *uri;
    char *x0c;
    char *name;
    char *idStr;
    void *filter;
    unsigned char type;
    char pad1d[0x24 - 0x1e];
    const char *db;
    unsigned int maxObj;
    void *x2c;
    void *x30;
    void *x34;
    void *x38;
    char pad3c[0x90 - 0x3c];
    void *x90;
    char str1[17];
    char str2[17];
};

struct sml_devInf {
    char pad00[8];
    unsigned char cmd;
    char pad09[0x14 - 0x09];
    unsigned char kind;
    char pad15[0x18 - 0x15];
    const char *uri;
    char pad1c[0x20 - 0x1c];
    const char *type;
    char pad24[0x2c - 0x24];
    void *data;
    unsigned short len;
    char pad32[64 - 0x32];
};

struct sml {
    const char *name;
    const char *uri;
    unsigned char seq;
    unsigned char mode;
    char pad0a[2];
    void (*notify)(void *ev);
    unsigned short maxSize;
    unsigned short maxMsg;
    unsigned int maxObj;
    unsigned char b24;
    unsigned char b25;
    char pad1a[0x60 - 0x1a];
    unsigned char phase;
    char pad61[0x68 - 0x61];
    struct sml_tgt tgt[5];
    struct sml_blob *blob;
    struct sml_dbs *dbs;
    struct sml_devInf *devInf;
    char pad40c[0x42c - 0x40c];
    struct sml_cfg *cfg;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned char sml_UIntToStr(char *dst, unsigned int v) __asm__("FUN_080b2d94");
void smlt_Dispatch(void *ev) __asm__("FUN_080b3ab4");
int smlc_Open(void *cb, int mode) __asm__("FUN_080c3fd0");
int smlc_AddTarget(void *t) __asm__("FUN_080c4214");
int smlc_AddItem(void *it) __asm__("FUN_080c4a70");
int smlc_Suspend(void) __asm__("FUN_080c4da4");

extern const char str_devinfUri[] __asm__("s_082d2f14");
extern const char str_devinfType[] __asm__("s_082d2f20");

int sml_Start(struct sml *s, struct sml_dbs *dbs, struct sml_blob *blob) __asm__("FUN_080b2df8");

int sml_Start(struct sml *s, struct sml_dbs *dbs, struct sml_blob *blob)
{
    int ret;
    int all = 1;
    unsigned int i;
    struct sml_cfg *cfg;
    struct sml_devInf *d;
    unsigned char mode;

    if (s == 0 || dbs == 0)
        return 18;
    if ((unsigned char)(dbs->n - 1) > 4)
        return 18;
    if ((unsigned char)(s->phase - 1) > 2) {
        ret = 19;
        goto out;
    }
    s->dbs = dbs;
    s->blob = blob;
    if (s->phase != 2) {
        cfg = s->cfg;
        ret = 1;
        if (cfg->mode == 5)
            goto out;
        s->name = cfg->info->name;
        s->uri = cfg->info->uri;
        s->mode = cfg->mode;
        s->seq = cfg->seq;
        s->maxObj = cfg->maxObj;
        s->notify = smlt_Dispatch;
        s->maxSize = 0x3408;
        s->maxMsg = 0;
        s->b24 = cfg->b21;
        s->b25 = cfg->b20;
        ret = smlc_Open(s, cfg->info->kind == 2);
        if (ret != 0)
            goto out;
        if (s->phase == 1)
            s->phase = 2;
    }
    for (i = 0; i < dbs->n; i++) {
        sml_UIntToStr(s->tgt[i].str1, dbs->item[i].id);
        sml_UIntToStr(s->tgt[i].str2, dbs->item[i].id + 1);
        s->tgt[i].uri = dbs->item[i].uri;
        s->tgt[i].name = s->tgt[i].str2;
        s->tgt[i].x0c = dbs->item[i].x04;
        s->tgt[i].idStr = s->tgt[i].str1;
        s->tgt[i].db = dbs->item[i].db;
        s->tgt[i].x2c = dbs->item[i].x0c;
        s->tgt[i].x30 = dbs->item[i].x10;
        s->tgt[i].x34 = dbs->item[i].x14;
        s->tgt[i].x38 = dbs->item[i].x18;
        s->tgt[i].maxObj = 0x19000;
        s->tgt[i].type = s->b24;
        s->tgt[i].x90 = dbs->item[i].x1c;
        if (s->cfg->mode == 2)
            s->tgt[i].filter = dbs->item[i].filter;
        if (dbs->item[i].id == 0)
            s->tgt[i].type = 1;
        else
            all = 0;
        if (s->tgt[i].x0c != 0 || s->cfg->info->kind == 1)
            smlc_AddTarget(&s->tgt[i]);
    }
    mode = s->cfg->mode;
    if (mode == 1 && (s->cfg->seq == 1 || all) && blob != 0 && blob->len != 0) {
        d = internStarRec_PAL_malloc(64);
        if (d != 0) {
            bt_memset(d, 0, 64);
            d->cmd = 33;
            d->kind = mode;
            d->uri = str_devinfUri;
            d->type = str_devinfType;
            d->data = blob->data;
            d->len = blob->len;
            smlc_AddItem(d);
            s->devInf = d;
        }
    }
    ret = 0;
out:
    if (ret != 0)
        smlc_Suspend();
    return ret;
}
