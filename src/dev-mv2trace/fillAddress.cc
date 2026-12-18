/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove */

extern "C" {
void *memset(void *p, int c, unsigned int n);
unsigned short htons(unsigned short v);
unsigned int inet_addr(const char *s);
}

struct C0804ca68 {
    int family;
    int port;
    const char *addr;
};

struct A0804ca68 {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned int addr __attribute__((packed));
    char zero[8];
} __attribute__((aligned(2)));

void fillAddress(const C0804ca68 *c, A0804ca68 *a) __asm__("FUN_0804ca68");

void fillAddress(const C0804ca68 *c, A0804ca68 *a)
{
    memset(a, 0, 16);
    a->family = c->family;
    a->port = htons(c->port);
    if (c->addr)
        a->addr = inet_addr(c->addr);
}
