/* asmtree-cflags: -gcc=2.95 -O1 */
struct xnode {
    char p0[0x10];
    struct xnode *next;
    struct xnode *child;
};

struct xwriter;

extern const char str_xml_decl[] __asm__("s_082a188c");
extern const char str_newline[] __asm__("s_082a186c");

void xml_write(struct xwriter *w, const char *s, int n) __asm__("FUN_08080480");
void xml_write_node(struct xwriter *w, struct xnode *n) __asm__("FUN_08080a00");

void xml_write_doc(struct xwriter *w, struct xnode *d) __asm__("FUN_080809a0");

void xml_write_doc(struct xwriter *w, struct xnode *d)
{
    struct xnode *c;

    xml_write(w, str_xml_decl, 0);
    for (c = d->child; c; c = c->next)
        xml_write_node(w, c);
    xml_write(w, str_newline, 1);
}
