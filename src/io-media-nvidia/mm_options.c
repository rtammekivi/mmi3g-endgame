/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: getopt=0x0804593c fputs=0x08045d5c exit=0x08045c78 strcmp=0x08045a50 optarg=0x083805a8 optind=0x083805dc _Stdout=0x08380548 */
struct node;

struct mod_funcs;

struct mm_log {
    const char *module;
    const struct mod_funcs *funcs;
};

struct mm_defaults {
    const struct mm_log *modules;
    const char *config;
    const char *config_text;
};

struct opt_key {
    const char *name;
    const char *attr;
};

struct mm_globals {
    char pad0[0x40];
    int x0;
    int x4;
    char pad[0x1c - 8];
    int x1c;
    char pad1[0x24 - 0x20];
    const char *path;
    struct node *config;
    struct node *global_options;
};

extern const struct mm_defaults mm_defaults __asm__("d_08296554");
extern char *optarg;
extern int optind;
extern char _Stdout[];
extern const char str_module_options[] __asm__("s_082a1170");
extern const char str_module[] __asm__("s_082a1180");
extern const char str_global_options[] __asm__("s_082a1160");
extern const char str_optstring[] __asm__("s_082a11b8");
extern const char str_root[] __asm__("s_082a11c8");
extern const char msg_bad_root[] __asm__("s_082a11d8");
extern const char str_dev_io_media[] __asm__("s_082a1228");

#define mm_globals (*(struct mm_globals *)0x08380904)
#define opt_stats (*(int *)0x08380804)
#define log_verbosity (*(int *)0x082c4788)
#define key_global ((const struct opt_key *)0x082a1188)
#define key_module ((const struct opt_key *)0x082a1190)
#define key_graph ((const struct opt_key *)0x082a1198)

int getopt(int argc, char **argv, const char *opts);
int fputs(const char *s, void *f);
void exit(int status);
int strcmp(const char *a, const char *b);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
struct node *config_load_file(const char *path, int flags) __asm__("FUN_0807c9c0");
struct node *config_load_text(const char *text, int flags) __asm__("FUN_0807cac0");
struct node *node_add(struct node *n, const char *name, const char *attr, const char *value) __asm__("FUN_080783a0");
char *node_name(struct node *n) __asm__("FUN_08077f40");
struct node *node_find(struct node *n, const char *name, const char *attr, const char *value) __asm__("FUN_08078300");
void parse_setting(char c, struct node *root, const struct opt_key *key) __asm__("FUN_0807bba0");

struct node *module_options(const char *module) __asm__("FUN_0807bd60");
int parse_options(int argc, char **argv) __asm__("FUN_0807bda0");

struct node *module_options(const char *module)
{
    if (module == 0)
        return mm_globals.global_options;
    return node_find(mm_globals.config, str_module_options, str_module, module);
}

int parse_options(int argc, char **argv)
{
    const struct mm_log *m = mm_defaults.modules;
    const char *config = mm_defaults.config;
    struct node *cfg;
    char *name;
    int c;

    while ((c = getopt(argc, argv, str_optstring)) != -1) {
        switch (c) {
        case 'c':
            config = optarg;
            break;
        case 'S':
            opt_stats = 1;
            break;
        case 'q':
            log_verbosity--;
            break;
        case 'D':
            log_verbosity++;
            break;
        case 'C':
            fputs(mm_defaults.config_text, _Stdout);
            exit(0);
        case '?':
            return -1;
        }
    }
    if (config)
        cfg = config_load_file(config, 0);
    else
        cfg = config_load_text(mm_defaults.config_text, 0);
    if (cfg == 0 || (mm_globals.global_options = node_add(cfg, str_global_options, 0, 0)) == 0)
        return -1;
    name = node_name(cfg);
    if (strcmp(name, str_root))
        io_log(0, 3, msg_bad_root, name, str_root);
    mm_globals.config = cfg;
    for (; m->funcs; m++)
        if (node_add(cfg, str_module_options, str_module, m->module) == 0)
            return -1;
    mm_globals.x0 = 2;
    mm_globals.x4 = 0x4000;
    mm_globals.path = str_dev_io_media;
    optind = 1;
    while ((c = getopt(argc, argv, str_optstring)) != -1) {
        switch (c) {
        case 'G':
            parse_setting(c, cfg, key_graph);
            break;
        case 'M':
            parse_setting(c, cfg, key_module);
            break;
        case 'o':
            parse_setting(c, cfg, key_global);
            break;
        case 'B':
            mm_globals.x1c = 1;
            break;
        }
    }
    return 0;
}
