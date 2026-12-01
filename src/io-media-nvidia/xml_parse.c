/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: _Ctype=0x083805a0 memcmp=0x08045828 */
struct mbuf {
    char *data;
    int len;
    int max;
};

struct xnode {
    int type;
};

extern const short *_Ctype;
extern const char str_gt[] __asm__("d_082a17e0");
extern const char str_pi_end[] __asm__("d_082a17e4");
extern const char str_comment_end[] __asm__("d_082a17e8");

int memcmp(const void *a, const void *b, unsigned n);
struct mbuf *mbuf_new(int size) __asm__("FUN_0807eea0");
int mbuf_grow(struct mbuf *b, int n) __asm__("FUN_0807ef00");
void xnode_clear(struct xnode *n) __asm__("FUN_0807f1c0");
struct xnode *xml_tag(struct xnode *p, struct mbuf *tok) __asm__("FUN_0807fc40");
int xml_text(struct xnode *p, struct mbuf *tok) __asm__("FUN_0807fd00");

#define xml_tok (*(struct mbuf **)0x08380980)

int xml_parse(struct xnode *d, int (*get)(void *), void *arg) __asm__("FUN_0807fe00");

int xml_parse(struct xnode *d, int (*get)(void *), void *arg)
{
    int c;
    int state;
    int ws;
    struct xnode *cur;
    const char *end;
    int kind;
    int endlen;

    if (d->type != 1)
        return -1;
    xnode_clear(d);
    if (xml_tok == 0 && (xml_tok = mbuf_new(200)) == 0)
        return -1;
    xml_tok->len = 0;
    state = 0;
    ws = 1;
    cur = d;
    end = str_gt;
    kind = 0;
    endlen = 0;
    while ((c = get(arg)) != -1) {
        switch (state) {
        case 0:
            if (c == '<') {
                if (!ws && cur->type == 2)
                    xml_text(cur, xml_tok);
                xml_tok->len = 0;
                state = 1;
            }
            if (c > ' ')
                ws = 0;
            break;
        case 1:
            if ((_Ctype[c] & 0x212) || c == '_' || c == ':' || c == '/') {
                end = str_gt;
                kind = 1;
                endlen = 1;
                state = 3;
            } else if (c == '!') {
                end = str_gt;
                endlen = 1;
                kind = 3;
                state = 3;
            } else if (c == '?') {
                end = str_pi_end;
                endlen = 2;
                state = 3;
            } else if (c == '-')
                state = 2;
            else {
                end = str_gt;
                endlen = 1;
                kind = 0;
                state = 3;
            }
            break;
        case 2:
            if (c != '-') {
                end = str_gt;
                endlen = 1;
                kind = 0;
            } else if (xml_tok->len > 2) {
                end = str_comment_end;
                endlen = 3;
                kind = 2;
                state = 3;
            }
            break;
        case 3:
            if (c == end[endlen - 1] && xml_tok->len > endlen) {
                xml_tok->data[xml_tok->len++] = c;
                if (memcmp(xml_tok->data + (xml_tok->len - endlen), end, endlen) == 0) {
                    xml_tok->data[xml_tok->len] = 0;
                    if (kind == 1)
                        cur = xml_tag(cur, xml_tok);
                    state = 0;
                    xml_tok->len = 0;
                    ws = 1;
                    continue;
                }
            }
            if (kind == 1) {
                if (c <= ' ') {
                    if (ws)
                        continue;
                    c = ' ';
                    ws = 1;
                } else
                    ws = 0;
            }
            break;
        }
        if (xml_tok->len >= xml_tok->max - 5 && mbuf_grow(xml_tok, xml_tok->max + 200) == -1)
            return -1;
        if (c > 31 || c == '\t' || c == '\n' || c == '\f') {
            xml_tok->data[xml_tok->len++] = c;
            xml_tok->data[xml_tok->len] = 0;
        }
    }
    return 0;
}
