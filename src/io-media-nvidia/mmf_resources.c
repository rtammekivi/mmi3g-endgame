/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: strcmp=0x08045a50 strtol=0x080454bc strtoll=0x0804533c strtod=0x08045528 MmSetResourceValue=0x08086d40 */
struct node;

extern const char str_mmf[] __asm__("s_082a18d0");
extern const char str_resource[] __asm__("s_082a19f0");
extern const char str_name[] __asm__("s_082a19fc");
extern const char msg_missing[] __asm__("s_082a19c0");
extern const char str_type[] __asm__("s_082a1a04");
extern const char str_value[] __asm__("s_082a1a0c");
extern const char str_optional[] __asm__("s_082a1a14");
extern const char str_no[] __asm__("s_082a1a20");
extern const char str_yes[] __asm__("s_082a1a24");
extern const char msg_bad_optional[] __asm__("s_082a1a28");
extern const char str_long[] __asm__("s_082a1a5c");
extern const char str_longlong[] __asm__("s_082a1a64");
extern const char str_float[] __asm__("s_082a1a70");
extern const char str_string[] __asm__("s_082a1a78");
extern const char msg_bad_type[] __asm__("s_082a1a80");
extern const char msg_setting[] __asm__("s_082a1aac");
extern const char msg_failed[] __asm__("s_082a1ad4");
extern const char msg_unsupported[] __asm__("s_082a1af0");

int strcmp(const char *a, const char *b);
long strtol(const char *s, char **end, int base);
long long strtoll(const char *s, char **end, int base);
double strtod(const char *s, char **end);
int MmSetResourceValue(void *mm, const char *name, void *value);
char *node_name(struct node *n) __asm__("FUN_08077f40");
struct node *node_child_at(struct node *n, unsigned i) __asm__("FUN_08078240");
char *node_get_attr(struct node *n, const char *name) __asm__("FUN_080781c0");
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");

int mmf_resources(void *mm, struct node *n) __asm__("FUN_080813a0");

static __inline__ char *req_attr(struct node *c, const char *k)
{
    char *s = node_get_attr(c, k);

    if (s == 0)
        io_log(str_mmf, 2, msg_missing, k);
    return s;
}

int mmf_resources(void *mm, struct node *n)
{
    union {
        long l;
        long long ll;
        float f;
    } val;
    unsigned i;
    struct node *c;
    char *name, *type, *value, *opt;
    void *pv;
    int r;

    if (n) {
        i = 0;
        while ((c = node_child_at(n, i++)) != 0) {
            name = node_name(c);
            if (strcmp(name, str_resource))
                continue;
            if ((name = req_attr(c, str_name)) == 0)
                continue;
            if ((type = req_attr(c, str_type)) == 0)
                continue;
            if ((value = req_attr(c, str_value)) == 0)
                continue;
            pv = &val;
            opt = node_get_attr(c, str_optional);
            if (opt) {
                if (strcmp(opt, str_no)) {
                    if (strcmp(opt, str_yes)) {
                        io_log(str_mmf, 2, msg_bad_optional, name);
                        return 22;
                    }
                } else
                    opt = 0;
            }
            if (strcmp(type, str_long) == 0)
                val.l = strtol(value, 0, 0);
            else if (strcmp(type, str_longlong) == 0)
                val.ll = strtoll(value, 0, 0);
            else if (strcmp(type, str_float) == 0)
                val.f = strtod(value, 0);
            else if (strcmp(type, str_string) == 0)
                pv = value;
            else {
                io_log(str_mmf, 2, msg_bad_type, name, type);
                return 22;
            }
            io_log(str_mmf, 6, msg_setting, type, name, value);
            r = MmSetResourceValue(mm, name, pv);
            if (r) {
                if (opt == 0 || r != 0xfc0) {
                    io_log(str_mmf, 2, msg_failed, name, r);
                    return r;
                }
                io_log(str_mmf, 7, msg_unsupported, name);
            }
        }
    }
    return 0;
}
