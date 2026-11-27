/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"
#include "obexreg.h"

struct obex_slot {
    struct dl link;
    char pad8[0x2d8 - 8];
};

struct obex_g {
    int state;
    unsigned char lockDepth;
    char pad5[3];
    struct dl pool;
    struct obex_slot slots[2];
    char pad5c0[0x10];
    struct dl *clients;
    struct dl *servers;
    char pad5d8[0x30];
};

extern struct obex_g obex_g __asm__("d_083d4e54");
extern struct dl obex_clients __asm__("d_083d5414");
extern struct dl obex_servers __asm__("d_083d541c");

int obex_init(void) __asm__("FUN_081e5be4");

static __inline__ void obex_listInit(struct dl *h)
{
    h->prev = h;
    h->next = h;
}

int obex_init(void)
{
    unsigned i;

    bt_memset(&obex_g, 0, sizeof(obex_g));
    obex_listInit(&obex_g.pool);
    for (i = 0; i < 2; i++)
        dl_insertTail(&obex_g.pool, &obex_g.slots[i].link);
    obex_listInit(&obex_clients);
    obex_g.clients = &obex_clients;
    obex_g.state = 1;
    obex_listInit(&obex_servers);
    obex_g.servers = &obex_servers;
    return 1;
}
