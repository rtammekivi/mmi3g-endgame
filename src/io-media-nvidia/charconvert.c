/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 malloc=0x08045300 free=0x08045e64 */
struct err {
    int code;
    int pad[3];
};

struct ctrl_cfg {
    int pad[2];
    int x8;
};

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

int charconvert_set(void **owner, const char *name, const char *val, int len) __asm__("FUN_08083440");
int *charconvert_open(struct ctrl_cfg *cfg) __asm__("FUN_08083540");
void charconvert_close(int *p) __asm__("FUN_08083580");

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
