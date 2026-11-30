/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 malloc=0x08045300 free=0x08045e64 dlopen=0x08045738 dlsym=0x080458b8 dlclose=0x08045450 */
struct err {
    int code;
    int pad[3];
};

struct ctrl_cfg {
    int pad[2];
    int x8;
};

struct ctrl_node {
    int pad;
    void *node;
};

struct ctrl_funcs;

extern const struct ctrl_funcs charconvert_funcs __asm__("d_082a2098");
extern const char str_utf8hook[] __asm__("s_082a20b0");
extern const char str_convert_setup[] __asm__("s_082a20bc");
extern const char str_convert_to_utf8[] __asm__("s_082a20cc");
extern const char str_mmf[] __asm__("s_082a20dc");
extern const char msg_no_load[] __asm__("s_082a20e0");
extern void *convert_to_utf8 __asm__("d_0838098c");
extern const char str_default_encoding[] __asm__("s_082a1fdc");
extern const struct err err_no_resource __asm__("d_082a1ff0");
extern const char msg_no_resource[] __asm__("s_082a2000");
extern const struct err err_dll_failed __asm__("d_082a2030");
extern const char msg_dll_failed[] __asm__("s_082a2040");
extern const struct err err_invalid __asm__("d_082a2060");
extern const char msg_invalid[] __asm__("s_082a2070");

extern int (*convert_setup)(const char *enc, int plus) __asm__("d_08380990");

int strcmp(const char *a, const char *b);
void *malloc(unsigned n);
void free(void *p);
void iom_set_error(void *owner, const struct err *err, const char *fmt, ...) __asm__("FUN_0807c5e0");

void *dlopen(const char *path, int mode);
void *dlsym(void *h, const char *name);
int dlclose(void *h);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
char *node_get_attr(void *n, const char *name) __asm__("FUN_080781c0");
int ctrl_register(void *dll, const struct ctrl_funcs *funcs, void *cfg) __asm__("FUN_08078800");

int charconvert_set(void **owner, const char *name, const char *val, int len) __asm__("FUN_08083440");
int *charconvert_open(struct ctrl_cfg *cfg) __asm__("FUN_08083540");
void charconvert_close(int *p) __asm__("FUN_08083580");
int charconvert_init(void *dll, struct ctrl_node *n) __asm__("FUN_080835a0");

int charconvert_set(void **owner, const char *name, const char *val, int len)
{
    int plus;
    const char *p;
    int r = -1;

    if (strcmp(name, str_default_encoding))
        iom_set_error(*owner, &err_no_resource, msg_no_resource, name);
    else {
        p = val;
        if (len && p[len - 1] == 0) {
            char c = *p;
            plus = *p++ == '+';
            if (plus || c == '-') {
                if (convert_setup(p, plus) == 0)
                    return 0;
                iom_set_error(*owner, &err_dll_failed, msg_dll_failed);
                return -1;
            }
        }
        iom_set_error(*owner, &err_invalid, msg_invalid, name);
    }
    return r;
}

int *charconvert_open(struct ctrl_cfg *cfg)
{
    int *p = malloc(4);

    if (p)
        *p = cfg->x8;
    return p;
}

void charconvert_close(int *p)
{
    free(p);
}

int charconvert_init(void *dll, struct ctrl_node *n)
{
    char *path;
    void *h;
    void **p;
    void **q;

    path = node_get_attr(n->node, str_utf8hook);
    if (path == 0 || *path == 0)
        return 0;
    h = dlopen(path, 0x202);
    if (h) {
        p = &convert_to_utf8;
        if ((*p = dlsym(h, str_convert_to_utf8)) != 0)
            goto found;
    }
    io_log(str_mmf, 1, msg_no_load, path, str_convert_to_utf8);
    if (h)
        dlclose(h);
    return -1;
found:
    q = (void **)&convert_setup;
    if ((*q = dlsym(h, str_convert_setup)) != 0 && ctrl_register(dll, &charconvert_funcs, n))
        return -1;
    return 0;
}
