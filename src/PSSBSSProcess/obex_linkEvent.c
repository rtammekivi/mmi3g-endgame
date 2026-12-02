/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

struct obex_linkev {
    unsigned char f0;
    unsigned char f1;
    char pad2[14];
    struct obex_acl *acl;
    unsigned char f14;
    char pad15[3];
    int f18;
};

struct obex_glob {
    char pad0[0x30];
    int f30;
};

extern struct obex_glob obex_glob __asm__("d_083d545c");

int obex_linkEvent(struct obex_linkev *e, unsigned char ev, int arg) __asm__("FUN_081e7144");

int obex_linkEvent(struct obex_linkev *e, unsigned char ev, int arg)
{
    int handled = 0;
    struct obex_link *l = (struct obex_link *)obex_links.next;
    struct obex_link *next;

    for (; l != (struct obex_link *)&obex_links; l = next) {
        if (l->acl != 0 && l->acl->dev == e->acl->dev && (l->flags & 2) != 0) {
            l->f10 = e->f1;
            l->f34 = e->acl;
            if (ev == 5) {
                if (arg)
                    l->flags &= ~1;
                else
                    l->flags |= 1;
            } else if (ev == 6)
                l->flags &= ~1;
            else if (ev == 8)
                l->f20 = e->acl;
            else if (ev == 7) {
                l->f18 = e->f14;
                l->f1c = e->f18;
            } else if (ev == 4)
                obex_glob.f30 = 1;
            next = (struct obex_link *)l->dl.next;
            if (ev != 4 || (l->flags & 16)) {
                l->cb(l, ev, arg);
                handled = 1;
            }
        } else
            next = (struct obex_link *)l->dl.next;
    }

    return handled;
}
