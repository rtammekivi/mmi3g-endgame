/* asmtree-cflags: -gcc=2.95 -O1 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    int type;
    struct xnode *root;
    struct xnode *parent;
    struct xnode **prev;
    struct xnode *next;
    struct xnode *child;
    union {
        struct {
            struct xnode *attrs;
            struct mbuf name;
        } el;
        struct {
            struct mbuf name;
            struct mbuf value;
        } attr;
    } u;
};

struct xwriter {
    int (*write)(void *arg, const char *s, int n);
    void *arg;
    int indent;
};

extern const char str_gt[] __asm__("s_082a17e0");
extern const char msg_ent_no_string[] __asm__("s_082a1830");
extern const char str_open[] __asm__("s_082a1844");
extern const char msg_bad_attr[] __asm__("s_082a1848");
extern const char str_space[] __asm__("s_082a1860");
extern const char str_eq_quote[] __asm__("s_082a1864");
extern const char str_quote[] __asm__("s_082a1868");
extern const char str_newline[] __asm__("s_082a186c");
extern const char str_close[] __asm__("s_082a1870");
extern const char str_empty_close[] __asm__("s_082a1874");

void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));
void xml_write(struct xwriter *w, const char *s, int n) __asm__("FUN_08080480");
void xml_write_buf(struct xwriter *w, struct mbuf *b) __asm__("FUN_080805a0");
void xml_write_escaped(struct xwriter *w, struct mbuf *b) __asm__("FUN_080805c0");
void xml_write_node(struct xwriter *w, struct xnode *n) __asm__("FUN_08080a00");

void xml_write_element(struct xwriter *w, struct xnode *e) __asm__("FUN_08080760");

void xml_write_element(struct xwriter *w, struct xnode *e)
{
    struct xnode *c;
    int nl;

    if (e->u.el.name.len == 0)
        xml_error(w, msg_ent_no_string);
    xml_write(w, str_open, 2);
    w->indent += 2;
    xml_write_buf(w, &e->u.el.name);
    for (c = e->u.el.attrs; c; c = c->next) {
        if (c->type != 3)
            xml_error(w, msg_bad_attr);
        if (c->u.attr.name.len) {
            xml_write(w, str_space, 1);
            xml_write_buf(w, &c->u.attr.name);
            if (c->u.attr.value.len) {
                xml_write(w, str_eq_quote, 2);
                xml_write_escaped(w, &c->u.attr.value);
                xml_write(w, str_quote, 1);
            }
        }
    }
    if (e->child) {
        nl = 0;
        xml_write(w, str_gt, 1);
        for (c = e->child; c; c = c->next)
            if (c->type == 2) {
                nl++;
                break;
            }
        for (c = e->child; c; c = c->next) {
            if (nl && c->type != 2)
                xml_write(w, str_newline, 1);
            xml_write_node(w, c);
        }
        w->indent -= 2;
        if (nl)
            xml_write(w, str_newline, 1);
        xml_write(w, str_close, 2);
        xml_write_buf(w, &e->u.el.name);
        xml_write(w, str_gt, 1);
    } else {
        xml_write(w, str_empty_close, 3);
        w->indent -= 2;
    }
}
