/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 AoHoldAll=0x08045840 getenv=0x08045198 */
struct node;

struct mod_cfg {
    void *mod;
    struct node *node;
};

extern const char str_keepdlls[] __asm__("s_082a193c");
extern const char keep_modes[3][5] __asm__("s_082a1945");
extern const char str_dlldir[] __asm__("s_082a1934");
extern const char str_noaddonpath[] __asm__("s_082a1998");
extern const char str_mmf[] __asm__("s_082a18d0");
extern const char msg_init_failed[] __asm__("s_082a19a4");
extern const char msg_bad_keep[] __asm__("s_082a1954");

int strcmp(const char *a, const char *b);
void AoHoldAll(void);
char *getenv(const char *name);
int MmInitialize(const char *path);
char *node_get_attr(struct node *n, const char *name) __asm__("FUN_080781c0");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int mmf_start(void *a, struct mod_cfg *c) __asm__("FUN_080835a0");

int mmf_nop(void) __asm__("FUN_08081220");
int mmf_init(void *a, struct mod_cfg *c) __asm__("FUN_08081240");

int mmf_nop(void)
{
    return 0;
}

int mmf_init(void *a, struct mod_cfg *c)
{
    int keep = 0;
    char *v;
    char *d;
    int r;

    v = node_get_attr(c->node, str_keepdlls);
    if (v)
        while (strcmp(v, keep_modes[keep]))
            if (++keep == 3)
                goto bad;
    if (keep == 2)
        AoHoldAll();
    d = node_get_attr(c->node, str_dlldir);
    if (d && *d == '$')
        d = getenv(d + 1);
    if (d == 0 || *d == 0)
        d = (char *)str_noaddonpath;
    r = MmInitialize(d);
    if (r)
        io_log(str_mmf, 1, msg_init_failed, r);
    else {
        if (0) {
bad:
            io_log(str_mmf, 1, msg_bad_keep, str_keepdlls, v);
            return -1;
        }
        if (keep == 1)
            AoHoldAll();
        r = mmf_start(a, c);
    }
    return r;
}
