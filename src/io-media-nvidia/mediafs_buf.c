/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: free=0x08045e64 malloc=0x08045300 realloc=0x080457d4 strlen=0x08045d20 memcpy=0x0804524c */
struct mbuf {
    char *data;
    int len;
    int max;
};

void free(void *p);
void *malloc(unsigned n);
void *realloc(void *p, unsigned n);
unsigned strlen(const char *s);
void *memcpy(void *d, const void *s, unsigned n);

void mbuf_clear(struct mbuf *b) __asm__("FUN_0807ee20");
void mbuf_free(struct mbuf *b) __asm__("FUN_0807ee60");
struct mbuf *mbuf_new(int size) __asm__("FUN_0807eea0");
int mbuf_grow(struct mbuf *b, int n) __asm__("FUN_0807ef00");
int mbuf_append(struct mbuf *b, const char *s, int n) __asm__("FUN_0807ef60");
int mbuf_set(struct mbuf *b, const char *s, int n) __asm__("FUN_0807efe0");
struct mbuf *mbuf_dup(struct mbuf *b) __asm__("FUN_0807f000");

void mbuf_clear(struct mbuf *b)
{
    if (b->data)
        free(b->data);
    *b = (struct mbuf){ 0, 0, 0 };
}

void mbuf_free(struct mbuf *b)
{
    mbuf_clear(b);
    free(b);
}

struct mbuf *mbuf_new(int size)
{
    struct mbuf *b = malloc(sizeof(*b));

    if (b) {
        *b = (struct mbuf){ 0, 0, 0 };
        if (size && (b->data = malloc(size)) != 0)
            b->max = size;
    }
    return b;
}

int mbuf_grow(struct mbuf *b, int n)
{
    char *p;

    if (n <= b->len)
        n = b->len + 1;
    if (n > b->max) {
        p = realloc(b->data, n);
        if (p == 0)
            return -1;
        b->data = p;
        b->max = n;
    }
    return n;
}

int mbuf_append(struct mbuf *b, const char *s, int n)
{
    int need;

    if (n == 0)
        n = strlen(s);
    need = b->len + n + 1;
    if (need > b->max && mbuf_grow(b, need) == -1)
        return -1;
    memcpy(b->data + b->len, s, n);
    b->len += n;
    b->data[b->len] = 0;
    return 0;
}

int mbuf_set(struct mbuf *b, const char *s, int n)
{
    b->len = 0;
    return mbuf_append(b, s, n);
}

struct mbuf *mbuf_dup(struct mbuf *b)
{
    struct mbuf *c = mbuf_new(b->len + 1);

    if (c) {
        memcpy(c->data, b->data, b->len + 1);
        c->len = b->len;
    }
    return c;
}
