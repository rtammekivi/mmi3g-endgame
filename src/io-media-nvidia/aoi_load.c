/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: AoSetLogger=0x080452dc AoAddStatic=0x08045174 strcmp=0x08045a50 AoHoldAll=0x08045840 AoAdd=0x0804536c AoHold=0x080454b0 AoReleaseAll=0x08045168 */
struct node;

struct aoi_cfg {
    int x0;
    struct node *root;
};

extern const char str_aoi[] __asm__("d_082a263c");
extern const char str_load[] __asm__("s_082a2640");
extern const char msg_unexpected[] __asm__("s_082a2648");
extern const char msg_missing[] __asm__("s_082a267c");
extern const char str_keep[] __asm__("s_082a26b8");
extern const char msg_yes_no[] __asm__("s_082a26c8");
extern const char msg_no_dll[] __asm__("s_082a270c");

#define str_dll ((const char *)0x082a2678)
#define str_yes ((const char *)0x082a26c0)
#define str_no ((const char *)0x082a26c4)
extern void *aoi_statics[] __asm__("d_08296098");

void AoSetLogger(void *fn);
int AoAddStatic(void *ctrl);
int strcmp(const char *a, const char *b);
void AoHoldAll(void);
void *AoAdd(const char *path);
int AoHold(void *h);
void AoReleaseAll(void);
void aoi_logger() __asm__("FUN_08088920");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
char *node_name(struct node *n) __asm__("FUN_08077f40");
char *node_get_attr(struct node *n, const char *name) __asm__("FUN_080781c0");
struct node *node_child_at(struct node *n, unsigned i) __asm__("FUN_08078240");
int aoi_load(void *unused, struct aoi_cfg *cfg) __asm__("FUN_08088960");

int aoi_load(void *unused, struct aoi_cfg *cfg)
{
    int ret = 0;
    unsigned i;
    struct node *n;
    char *name;
    char *dll;
    char *k;
    int keep;
    void *h;
    void *p;

    AoSetLogger(aoi_logger);
    i = 0;
    while ((p = aoi_statics[i++]) != 0)
        AoAddStatic(p);
    i = 0;
    while ((n = node_child_at(cfg->root, i++)) != 0) {
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        __asm__ volatile ("");
        name = node_name(n);
        if (strcmp(name, str_load)) {
            io_log(str_aoi, 3, msg_unexpected, name);
            continue;
        }
        dll = node_get_attr(n, str_dll);
        if (!dll) {
            io_log(str_aoi, 3, msg_missing, i, str_dll);
            continue;
        }
        keep = 0;
        k = node_get_attr(n, str_keep);
        if (k) {
            if (!strcmp(k, str_yes))
                keep = 1;
            else if (strcmp(k, str_no))
                io_log(str_aoi, 3, msg_yes_no, str_keep, k);
        }
        if (keep)
            AoHoldAll();
        h = AoAdd(dll);
        if (!h) {
            io_log(str_aoi, 1, msg_no_dll, dll);
            ret = -1;
        }
        if (keep) {
            if (h)
                AoHold(h);
            AoReleaseAll();
        }
    }
    return ret;
}
