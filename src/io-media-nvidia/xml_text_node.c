/* asmtree-cflags: -gcc=2.95 -O1 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode;

struct mbuf *mbuf_new(int size) __asm__("FUN_0807eea0");
int mbuf_grow(struct mbuf *b, int n) __asm__("FUN_0807ef00");
int xml_unescape(const char *s, int n, char *out, int max) __asm__("FUN_0807f500");
int xnode_add_text(struct xnode *p, const char *s, int n) __asm__("FUN_0807fb00");

int xml_text(struct xnode *p, struct mbuf *tok) __asm__("FUN_0807fd00");

#define xml_textbuf (*(struct mbuf **)0x0838097c)

int xml_text(struct xnode *p, struct mbuf *tok)
{
    int n;
    struct mbuf *b;

    if (xml_textbuf == 0 && (xml_textbuf = mbuf_new(tok->len + 100)) == 0)
        return -1;
    if (tok->len > xml_textbuf->max - 1)
        mbuf_grow(xml_textbuf, tok->len + 200);
    xml_textbuf->len = 0;
    for (;;) {
        n = xml_unescape(tok->data, tok->len, xml_textbuf->data, xml_textbuf->max - 1);
        if (n == -1)
            return -1;
        if (n < xml_textbuf->max - 1)
            break;
        if (mbuf_grow(xml_textbuf, n + 200) == -1)
            return -1;
    }
    xml_textbuf->data[n] = 0;
    b = xml_textbuf;
    b->len = n;
    return xnode_add_text(p, b->data, n);
}
