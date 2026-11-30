/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;
struct smlt_ops;

struct sml_ent {
    struct smlt_ops *ops;
    int pad[3];
};

struct sml_info {
    unsigned char kind;
    unsigned char count;
    char pad2[14];
    struct sml_ent ent[8];
};

struct sml_cfg {
    unsigned char mode;
    char pad1[7];
    struct sml_info *info;
    int f12;
    char pad16[8];
    int f24;
};

struct smlt_cfg {
    void (*next)(void);
    unsigned char kind;
    unsigned char mode;
};

struct smlt_len {
    unsigned short len;
    unsigned short max;
    int f4;
};

struct sml {
    char pad0[28];
    struct smlt_cfg tcfg;
    char pad36[60];
    unsigned char f96;
    unsigned char f97;
    char pad98[2];
    unsigned short timeout;
    char pad102[0x40c - 102];
    struct smlt *transports[8];
    struct sml_cfg *cfg;
};

void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void sml_NextTransport(void) __asm__("FUN_080b3a04");
struct smlt *smlt_Create(struct smlt_ops *ops, struct smlt_cfg *c) __asm__("FUN_080b3ad0");
int smlt_Send(struct smlt *t, struct smlt_len *len) __asm__("FUN_080b3b58");
int smlt_Close(struct smlt *t) __asm__("FUN_080b3b30");

int sml_Init(struct sml_cfg *cfg, struct sml **out) __asm__("FUN_080b29f8");

int sml_Init(struct sml_cfg *cfg, struct sml **out)
{
    unsigned int ret = 0;
    struct sml *s;
    unsigned int i;
    struct smlt *t;
    struct smlt_len len;

    if (cfg == 0 || out == 0 || cfg->f12 == 0)
        return 18;
    *out = 0;
    if (cfg->info->count > 1)
        return 18;
    if ((unsigned char)(cfg->info->kind - 1) > 1)
        return 18;
    if (cfg->mode - 1U > 1)
        return 18;
    s = internStarRec_PAL_malloc(sizeof(*s));
    if (s == 0)
        return 12;
    bt_memset(s, 0, sizeof(*s));
    s->timeout = 500;
    s->cfg = cfg;
    s->tcfg.next = sml_NextTransport;
    s->tcfg.kind = cfg->info->kind;
    s->tcfg.mode = cfg->mode;
    len.len = 0x3408;
    len.max = ret;
    len.f4 = cfg->f24;
    for (i = 0; i < cfg->info->count; i++) {
        t = s->transports[i] = smlt_Create(cfg->info->ent[i].ops, &s->tcfg);
        if (t == 0) {
            ret = 1;
            goto out;
        }
        smlt_Send(t, &len);
    }
    if (s->cfg->info->kind == 1) {
        s->f96 = 1;
        s->f97 = 0;
    } else {
        s->f96 = 3;
        s->f97 = 1;
    }
    *out = s;
out:
    if (ret != 0 && s != 0) {
        if (s->transports[0] != 0)
            smlt_Close(s->transports[0]);
        internStarRec_PAL_free(s);
    }
    return ret;
}
