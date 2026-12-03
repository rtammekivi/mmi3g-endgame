/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct sml_tgt {
    char pad00[62];
    char anchor[17];
    char next[17];
    char pad60[184 - 96];
};

struct sml_dbItem {
    char pad00[0x20];
    union {
        unsigned int last;
    } u;
    char next[56 - 0x24];
};

struct sml_dbs {
    unsigned char n;
    char pad1[3];
    struct sml_dbItem item[5];
};

struct sml_blob {
    void *data;
    unsigned short len;
};

struct sml_devInf {
    int x00[2];
    unsigned int cmd : 8;
    unsigned int : 24;
    int x0c[2];
    unsigned int kind : 8;
    unsigned int : 24;
    const char *uri;
    int x1c;
    const char *type;
    int x24[2];
    void *data;
    unsigned short len;
    unsigned short x32;
    int x34[3];
};

struct sml_cred {
    const char *type;
    void *user;
    void *pass;
    int x0c;
    void *data;
    unsigned short len;
};

struct sml_chal {
    const char *type;
    void *x04;
    void *x08;
    void *x0c;
    void *x10;
    unsigned short len;
    char pad16[36 - 0x16];
};

struct sml_auth {
    void *x00;
    char *type;
    void *user;
    void *pass;
    int x0c;
    char nonce[16];
    union {
        unsigned short noncelen;
    } l;
};

struct sml_srvAuth {
    void *x00;
    char *type;
    void *x04;
    void *x08;
    void *x0c;
    void *x10;
    unsigned short len;
};

struct sml_link {
    void *x00;
    void *x04;
    void *x08;
    void *x0c;
};

struct sml_tcfg {
    char pad0[12];
    void *arg;
};

struct sml_cfg {
    unsigned char mode;
    unsigned char seq;
    char pad2[6];
    struct sml_tcfg *t;
};

struct sml {
    char pad00[4];
    void *uri;
    char pad08[36 - 8];
    struct sml_cred cred;
    char pad3c[96 - 60];
    unsigned char phase;
    unsigned char tgtIdx;
    unsigned char flags;
    char pad63;
    unsigned short status;
    char pad66[2];
    struct sml_tgt tgt[5];
    struct sml_blob *blob;
    struct sml_dbs *dbs;
    struct sml_devInf *devInf;
    struct smlt *transports[1];
    struct sml_link link;
    void *rxbuf;
    struct sml_auth *auth;
    struct sml_srvAuth *srvAuth;
    struct sml_cfg *cfg;
};

struct sml_evt {
    unsigned char type;
    unsigned short code;
    int x04;
    char *p8;
    void *x0c;
    union {
        unsigned char b;
        void *p;
    } x10;
    union {
        unsigned short s;
        void *p;
    } x14;
    union {
        unsigned short s;
        void *p;
    } x18;
    char pad1c[0x24 - 0x1c];
    const unsigned char *p24;
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
unsigned short bt_os_strlen(const char *s) __asm__("FUN_081d5cac");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int smlc_SetStatus(unsigned short status) __asm__("FUN_080c4300");
int smlc_SetCred(struct sml_cred *c) __asm__("FUN_080c43c4");
int smlc_CheckChallenge(struct sml_chal *c) __asm__("FUN_080c459c");
int smlc_Cancel(void) __asm__("FUN_080c4660");
int smlc_TakeData(void **out) __asm__("FUN_080c46b8");
int smlc_AddItem(struct sml_devInf *it) __asm__("FUN_080c4a70");
int smlc_SetPending(unsigned short id, void *data) __asm__("FUN_080c4b88");
int smlt_Open(struct smlt *t, void *cb, void *ctx, void *arg) __asm__("FUN_080b3c84");
int smlt_Recv(struct smlt *t, void *buf, void *msg) __asm__("FUN_080b3cb8");
int sml_Process(struct sml *s) __asm__("FUN_080b31e4");

int sml_HandleEvent(struct sml *s, struct sml_evt *e) __asm__("FUN_080b32b4");

extern const char str_authBasic[] __asm__("s_082d2ee0");
extern const char str_authMd5[] __asm__("s_082d2ef4");
extern const char str_authMac[] __asm__("s_082d2f04");
extern const char str_devinfUri[] __asm__("s_082d2f14");
extern const char str_devinfType[] __asm__("s_082d2f20");
extern const char str_devinf12[] __asm__("s_082d2f44");

static __inline__ unsigned int sml_StrToUInt(const char *p)
{
    unsigned int v = 0;

    while ((unsigned char)(*p - '0') <= 9) {
        v = v * 10 + *p - '0';
        p++;
    }
    return v;
}

int sml_HandleEvent(struct sml *self, struct sml_evt *e)
{
    int ret;
    unsigned int i;
    struct sml_devInf *d;
    struct sml_chal c;
    struct sml *s = self;

    switch (e->type) {
    case 10:
        if (e->code != 200)
            break;
        for (i = 0; i < 5; i++) {
            struct sml_tgt *t = &self->tgt[i];

            __asm__ volatile ("" : : "r" (self));
            if (e->p8 == (char *)t) {
                s->dbs->item[i].u.last = sml_StrToUInt(t->anchor);
                bt_memcpy(s->dbs->item[i].next, ((struct sml_tgt *)e->p8)->next,
                          bt_os_strlen(((struct sml_tgt *)e->p8)->next) + 1);
                break;
            }
        }
        break;
    case 9:
        smlc_SetStatus(403);
        break;
    case 8:
        if (s->auth != 0 && e->code == 200) {
            s->auth->l.noncelen = 0;
            if (e->x0c != 0 && (unsigned short)(e->x18.s - 1) <= 14) {
                bt_memcpy(s->auth->nonce, e->x14.p, e->x18.s);
                s->auth->l.noncelen = e->x18.s;
            }
        }
        s->status = e->code;
        s->cfg->seq = e->p8[8];
        break;
    case 14:
        return 1;
    case 15:
        s->uri = e->x10.p;
        break;
    case 5:
        s->link.x00 = e->x14.p;
        s->link.x04 = e->x18.p;
        s->link.x0c = e->x10.p;
        if (s->auth != 0)
            s->link.x08 = s->auth->user;
        else
            s->link.x08 = 0;
        smlt_Open(s->transports[s->tgtIdx], e->p8, &s->link, s->cfg->t[s->tgtIdx].arg);
        break;
    case 7:
        if (s->rxbuf == 0)
            return 1;
        if (smlt_Recv(s->transports[s->tgtIdx], e->p8, s->rxbuf) != 0 || e->code != 200)
            sml_Process(self);
        s->rxbuf = 0;
        break;
    case 3:
        if (e->x10.b != 28) {
            smlc_SetPending(200, 0);
            break;
        }
        if (e->p24 == 0) {
            smlc_SetPending(400, 0);
            break;
        }
        if ((bt_os_strcmp((const char *)e->p24, str_devinfUri) == 0 || bt_os_strcmp(e->p24, str_devinf12) == 0)
            && s->blob != 0 && s->blob->len != 0
            && (d = internStarRec_PAL_malloc(64)) != 0) {
            bt_memset(d, 0, 64);
            d->cmd = 35;
            d->kind = 1;
            if (bt_os_strcmp((const char *)e->p24, str_devinfUri) == 0)
                d->uri = str_devinfUri;
            else
                d->uri = str_devinf12;
            d->type = str_devinfType;
            d->data = s->blob->data;
            d->len = s->blob->len;
            if (smlc_AddItem(d) == 2) {
                smlc_SetPending(200, 0);
                s->devInf = d;
                break;
            }
        }
        smlc_SetPending(500, 0);
        break;
    case 6:
        if (e->p8 == (char *)s->devInf) {
            StarRec_PAL_MemFree(e->p8);
            s->devInf = 0;
        }
        break;
    case 4:
        smlc_SetPending(500, 0);
        break;
    case 17:
        StarRec_PAL_MemFree(e->p8);
        break;
    case 1:
        if (s->auth == 0 || (s->flags & 2)) {
            smlc_Cancel();
            break;
        }
        if (s->cred.type != 0 && bt_os_strcmp(e->p8, s->cred.type) == 0)
            s->flags |= 2;
        if (e->p8 != 0 && bt_os_strcmp(e->p8, str_authMd5) == 0
            && (s->auth->type == 0 || bt_os_strcmp(s->auth->type, str_authMac) != 0))
            s->cred.type = str_authMd5;
        else if (e->p8 != 0 && bt_os_strcmp(e->p8, str_authMac) == 0)
            s->cred.type = str_authMac;
        else if (e->p8 != 0 && bt_os_strcmp(e->p8, str_authBasic) == 0 && s->auth->type != 0
                 && bt_os_strcmp(s->auth->type, str_authBasic) == 0)
            s->cred.type = str_authBasic;
        else {
            smlc_Cancel();
            break;
        }
        s->cred.user = s->auth->user;
        s->cred.pass = s->auth->pass;
        s->cred.x0c = s->auth->x0c;
        s->cred.data = e->x10.p;
        s->cred.len = e->x14.s;
        ret = smlc_SetCred(&s->cred);
        if (ret != 0)
            goto out;
        break;
    case 2:
        if (s->srvAuth == 0) {
            smlc_TakeData(0);
            break;
        }
        bt_memset(&c, 0, sizeof c);
        c.type = e->p8;
        if (e->p8 != 0 && bt_os_strcmp(e->p8, str_authBasic) == 0 && s->srvAuth->type != 0
            && bt_os_strcmp(s->srvAuth->type, str_authBasic) == 0) {
            c.x04 = s->srvAuth->x04;
            c.x08 = s->srvAuth->x08;
        } else if ((e->p8 != 0 && bt_os_strcmp(e->p8, str_authMd5) == 0 && ((s->srvAuth->type != 0 && bt_os_strcmp(s->srvAuth->type, str_authBasic) == 0)
                        || (s->srvAuth->type != 0 && bt_os_strcmp(s->srvAuth->type, str_authMd5) == 0)))
                   || (e->p8 != 0 && bt_os_strcmp(e->p8, str_authMac) == 0)) {
            c.x04 = s->srvAuth->x04;
            c.x08 = s->srvAuth->x08;
            c.x0c = s->srvAuth->x0c;
            c.x10 = s->srvAuth->x10;
            c.len = s->srvAuth->len;
        } else {
            smlc_Cancel();
            break;
        }
        if (smlc_CheckChallenge(&c) == 0) {
            smlc_TakeData(0);
            break;
        }
        smlc_Cancel();
        break;
    case 11:
    case 12:
    case 13:
    case 16:
        break;
    }
    return 0;
out:
    return ret;
}
