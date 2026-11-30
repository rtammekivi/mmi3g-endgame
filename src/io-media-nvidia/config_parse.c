/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: _Ctype=0x083805a0 strlen=0x08045d20 */
struct node;

struct cfg_src {
    const char *name;
    char *(*read)(struct cfg_src *src);
    void *arg;
    unsigned line;
    int depth;
    unsigned char buf[0x800];
};

extern const short *_Ctype;
extern const char msg_eof[] __asm__("s_082a130c");
extern const char msg_bad_line[] __asm__("s_082a132c");

unsigned strlen(const char *s);
void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
struct node *node_new(const char *name) __asm__("FUN_08077d80");
int node_delete(struct node *n) __asm__("FUN_08077ea0");
int node_insert(struct node *n, struct node *c, int pos) __asm__("FUN_08078120");
int node_set_attr(struct node *n, const char *name, const char *value) __asm__("FUN_08077f60");

#define IS_SPACE(c) (_Ctype[c] & 0x144)
#define IS_ALPHA(c) (_Ctype[c] & 0x212)
#define IS_ALNUM(c) (_Ctype[c] & 0x232)

struct node *config_parse(struct cfg_src *src, struct node *parent) __asm__("FUN_0807c660");

struct node *config_parse(struct cfg_src *src, struct node *parent)
{
    unsigned char *p;
    unsigned c;
    char *name;
    char *val;
    char *e;
    char op;
    struct node *n;

    for (;;) {
        if (src->read(src) == 0) {
            if (src->depth == 0 && parent)
                return parent;
            io_log(0, 2, msg_eof, src->name);
            return 0;
        }
        src->line++;
        p = src->buf;
        c = *p;
        if (IS_SPACE(c))
            do
                c = *++p;
            while (IS_SPACE(c));
        if (c == 0 || c == '#')
            continue;
        if (IS_ALPHA(c) || c == '_') {
            name = (char *)p;
            do
                c = *++p;
            while (IS_ALNUM(c) || c == '_' || c == '-' || c == '.' || c == ':');
            *p = 0;
            while (IS_SPACE(c))
                c = *++p;
        } else
            name = 0;
        val = 0;
        op = c;
        if (op) {
            do
                c = *++p;
            while (IS_SPACE(c));
            if (c != 0 && c != '#') {
                val = (char *)p;
                e = val + strlen(val) - 1;
                while (IS_SPACE(*e))
                    *e-- = 0;
                if (c == '"' || c == '\'') {
                    if (e == val || *e != c)
                        op = '?';
                    else {
                        *e = 0;
                        val++;
                    }
                }
            }
        }
        if (op == '}' && name == 0 && val == 0 && parent && src->depth)
            return parent;
        if (op == '{' && val == 0) {
            n = node_new(name);
            if (n == 0)
                return 0;
            src->depth++;
            if (parent == 0) {
                if (config_parse(src, n) == 0) {
                    node_delete(n);
                    return 0;
                }
                return n;
            }
            if (node_insert(parent, n, -1) < 0) {
                node_delete(n);
                return 0;
            }
            if (config_parse(src, n) == 0)
                return 0;
            src->depth--;
            continue;
        }
        if (op == '=' && name && val && parent) {
            if (node_set_attr(parent, name, val) == 0)
                continue;
            return 0;
        }
        io_log(0, 2, msg_bad_line, src->line, src->name);
        return 0;
    }
}
