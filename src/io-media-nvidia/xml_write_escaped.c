/* asmtree-cflags: -gcc=2.95 -O1 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xwriter;

extern const char msg_no_memory[] __asm__("s_082a1824");

struct mbuf *mbuf_new(int size) __asm__("FUN_0807eea0");
void mbuf_free(struct mbuf *b) __asm__("FUN_0807ee60");
int mbuf_grow(struct mbuf *b, int n) __asm__("FUN_0807ef00");
struct mbuf *mbuf_dup(struct mbuf *b) __asm__("FUN_0807f000");
int xml_escape(const char *s, int n, char *out, unsigned max) __asm__("FUN_0807f700");
void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));
void xml_write(struct xwriter *w, const char *s, int n) __asm__("FUN_08080480");

void xml_write_escaped(struct xwriter *w, struct mbuf *b) __asm__("FUN_080805c0");

#define xml_escbuf (*(struct mbuf **)0x08380984)

void xml_write_escaped(struct xwriter *w, struct mbuf *b)
{
    int copied;
    int n;
    char *p;

    if (xml_escbuf == 0 && (xml_escbuf = mbuf_new(b->len + 200)) == 0)
        xml_error(w, msg_no_memory);
    if (b->len > xml_escbuf->max - 1)
        mbuf_grow(xml_escbuf, b->len + 200);
    xml_escbuf->len = 0;
    copied = 0;
    for (;;) {
        n = xml_escape(b->data, b->len, xml_escbuf->data, xml_escbuf->max - 1);
        if (n == -1) {
            if (copied || (b = mbuf_dup(b)) == 0)
                xml_error(w, msg_no_memory);
            for (p = b->data; *p; p++)
                if ((unsigned char)(*p - 32) > 94 && *p != '\n' && *p != '\r' && *p != '\t')
                    *p = '~';
            copied = 1;
            continue;
        }
        if (n < xml_escbuf->max - 1) {
            xml_escbuf->data[n] = 0;
            xml_escbuf->len = n;
            break;
        }
        if (mbuf_grow(xml_escbuf, n + 200) == -1)
            xml_error(w, msg_no_memory);
    }
    xml_write(w, xml_escbuf->data, xml_escbuf->len);
    if (copied)
        mbuf_free(b);
}
