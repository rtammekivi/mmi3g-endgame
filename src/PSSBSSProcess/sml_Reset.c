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
    void (*notify)(void);
    struct sml_info *info;
    char pad12[8];
    unsigned char f20;
    unsigned char f21;
};

struct sml_auth {
    const char *type;
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    union {
        unsigned short len;
        struct {
            void *nonce;
            unsigned short len;
            char pad6[10];
            unsigned short cnt;
        } n;
    } u;
};

struct sml_cred {
    const char *type;
    void *data;
    void *format;
    void *f12;
    union {
        unsigned short len;
        void *p;
    } u;
    unsigned short n;
};

struct sml_srvCred {
    const char *type;
    void *nonce;
    char pad8[4];
    unsigned short len;
};

struct sml {
    const char *name;
    const char *uri;
    unsigned char seq;
    unsigned char mode;
    char pad10[2];
    void (*dispatch)(void);
    unsigned short maxMsg;
    unsigned short f18;
    void (*notify)(void);
    unsigned char f24;
    unsigned char f25;
    char pad26[10];
    struct sml_cred cli;
    char pad60[72 - 60];
    struct sml_srvCred srv;
    char pad88[96 - 88];
    unsigned char state;
    char pad97[0x424 - 97];
    struct sml_auth *cliAuth;
    struct sml_auth *srvAuth;
    struct sml_cfg *cfg;
};

extern const char s_syncml_auth_basic[] __asm__("s_082d2ee0");
extern const char s_syncml_auth_md5[] __asm__("s_082d2ef4");
extern const char s_syncml_auth_MAC[] __asm__("s_082d2f04");

void smlt_Dispatch(void) __asm__("FUN_080b3ab4");
int smlc_Open(struct sml *s, int mode) __asm__("FUN_080c3fd0");
unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
int smlc_SetCred(struct sml_cred *c) __asm__("FUN_080c43c4");
int smlc_SetAuthResp(struct sml_srvCred *c) __asm__("FUN_080c44fc");
int smlc_Suspend(void) __asm__("FUN_080c4da4");

#define sml_StrEq(a, b) ((a) != 0 && bt_os_strcmp(a, b) == 0)

int sml_Reset(struct sml *s, struct sml_auth *cli, struct sml_auth *srv) __asm__("FUN_080b2b84");

int sml_Reset(struct sml *s, struct sml_auth *cli, struct sml_auth *srv)
{
    unsigned char *st;
    struct sml_cfg *cfg;
    int ret;

    if (s == 0)
        return 18;
    if (cli != 0 && cli->type != 0 && cli->f4 == 0)
        return 18;
    if (srv != 0 && srv->type != 0 && srv->f4 == 0)
        return 18;
    st = &s->state;
    ret = 19;
    if (s->state >= 1 && s->state <= 3) {
        s->cliAuth = cli;
        s->srvAuth = srv;
        if (s->state != 2) {
            cfg = s->cfg;
            ret = 1;
            if (cfg->mode == 5)
                goto out;
            s->name = cfg->info->name;
            s->uri = cfg->info->uri;
            s->mode = cfg->mode;
            s->seq = cfg->seq;
            s->notify = cfg->notify;
            s->dispatch = smlt_Dispatch;
            s->maxMsg = 0x3408;
            s->f18 = 0;
            s->f24 = cfg->f21;
            s->f25 = cfg->f20;
            ret = smlc_Open(s, cfg->info->kind == 2);
            if (ret != 0)
                goto out;
            if (*st == 1)
                *st = 2;
        }
        if (cli != 0 && cli->type != 0) {
            s->cli.type = cli->type;
            if (sml_StrEq(cli->type, s_syncml_auth_basic)) {
                s->cli.data = cli->f8;
                s->cli.format = cli->f12;
            } else if (sml_StrEq(cli->type, s_syncml_auth_md5) || sml_StrEq(cli->type, s_syncml_auth_MAC)) {
                s->cli.data = cli->f8;
                s->cli.format = cli->f12;
                s->cli.f12 = cli->f16;
                s->cli.u.p = &cli->u;
                s->cli.n = cli->u.n.cnt;
                if (s->cli.n == 0)
                    s->cli.n = 1;
            } else {
                s->cli.data = cli->f8;
                s->cli.format = cli->f12;
                s->cli.f12 = cli->f16;
                s->cli.u.len = cli->u.len;
            }
            if (smlc_SetCred(&s->cli) != 0) {
                ret = 1;
                goto out;
            }
        }
        if (srv != 0 && srv->type != 0) {
            s->srv.type = srv->type;
            if (sml_StrEq(srv->type, s_syncml_auth_md5) || sml_StrEq(srv->type, s_syncml_auth_MAC)) {
                s->srv.nonce = srv->u.n.nonce;
                s->srv.len = srv->u.n.len;
            }
            if (smlc_SetAuthResp(&s->srv) != 0) {
                ret = 1;
                goto out;
            }
        }
        ret = 0;
    }
out:
    if (ret != 0)
        smlc_Suspend();
    __asm__ volatile ("" : : "X" (ret));
    __asm__ volatile ("" : : "X" (ret));
    __asm__ volatile ("" : : "X" (ret));
    return ret;
}
