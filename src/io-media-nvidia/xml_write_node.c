/* asmtree-cflags: -gcc=2.95 -O1 */
struct xnode {
    unsigned type;
};

struct xwriter;

extern const char msg_bad_node[] __asm__("s_082a18b4");

void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));
void xml_write_element(struct xwriter *w, struct xnode *n) __asm__("FUN_08080760");
void xml_write_text(struct xwriter *w, struct xnode *n) __asm__("FUN_08080960");
void xml_write_doc(struct xwriter *w, struct xnode *n) __asm__("FUN_080809a0");

void xml_write_node(struct xwriter *w, struct xnode *n) __asm__("FUN_08080a00");

void xml_write_node(struct xwriter *w, struct xnode *n)
{
    switch (n->type) {
    case 1:
        xml_write_doc(w, n);
        break;
    case 2:
        xml_write_element(w, n);
        break;
    case 4:
        xml_write_text(w, n);
        break;
    default:
        xml_error(w, msg_bad_node);
    }
}
