/* asmtree-cflags: -gcc=2.95 -O1 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xwriter;

void xml_write(struct xwriter *w, const char *s, int n) __asm__("FUN_08080480");

void xml_write_buf(struct xwriter *w, struct mbuf *b) __asm__("FUN_080805a0");

void xml_write_buf(struct xwriter *w, struct mbuf *b)
{
    xml_write(w, b->data, b->len);
}
