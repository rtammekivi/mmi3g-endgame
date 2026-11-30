/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");

void obex_serverStore(struct obex *o) __asm__("FUN_081e5710");

void obex_serverStore(struct obex *o)
{
    unsigned char i;
    struct obex_req *r;

    if (o->f294 != -1 || o->ch.fc > 16)
        return;
    bt_memcpy(&o->f243[o->f242], (void *)o->ch.f4, o->ch.f14);
    o->f242 += o->ch.f14;
    if (o->f242 != o->ch.fc)
        return;
    for (i = 0; i < 1; i++) {
        if ((&o->f298)[i] != 0
            && bt_os_memeq(o->f243, o->f242, (void *)((struct obex_req *)(&o->f298)[i])->f0,
                           (unsigned char)((struct obex_req *)(&o->f298)[i])->f4) != 0) {
            if (o->ch.f22 == 0x80) {
                ((struct obex_req *)(&o->f298)[i])->f8 = i;
                o->f243[0] = 0xcb;
                o->f243[1] = 0;
                o->f243[2] = 0;
                o->f243[3] = 0;
                o->f243[4] = i;
                o->f242 = 5;
            } else {
                ((struct obex_req *)(&o->f298)[i])->f8 = -1;
                o->f242 = 0;
            }
            o->f294 = i;
            o->f243[o->f242] = 0x4a;
            r = (struct obex_req *)(&o->f298)[i];
            o->f243[o->f242 + 1] = ((unsigned char)r->f4 + 3) >> 8;
            o->f243[o->f242 + 2] = r->f4 + 3;
            bt_memcpy(&o->f243[o->f242 + 3], (void *)r->f0, (unsigned char)r->f4);
            o->f242 += ((struct obex_req *)(&o->f298)[i])->f4 + 3;
            return;
        }
    }
    o->f242 = 0;
}
