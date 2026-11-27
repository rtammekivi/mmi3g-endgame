/* asmtree-cflags: -gcc=2.95 -O1 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    char p0[0x18];
    struct mbuf text;
};

struct xwriter;

extern const char msg_chr_no_string[] __asm__("s_082a1878");

void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));
int xml_write_escaped(struct xwriter *w, struct mbuf *b) __asm__("FUN_080805c0");

int xml_write_text(struct xwriter *w, struct xnode *n) __asm__("FUN_08080960");

int xml_write_text(struct xwriter *w, struct xnode *n)
{
    if (n->text.len == 0)
        xml_error(w, msg_chr_no_string);
    return xml_write_escaped(w, &n->text);
}
