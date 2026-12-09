/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion --param max-crossjump-edges=3 */
#include "obsrv.h"
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
unsigned short obex_room(struct obapp_ent2 *e) __asm__("FUN_081e4018");

int obex_srvAddHeader(struct obsrv *p, unsigned char id, void *data, unsigned short len) __asm__("FUN_08223d24");

int obex_srvAddHeader(struct obsrv *p, unsigned char id, void *data, unsigned short len)
{
    int ret;
    struct obapp_ent2 *e;
    unsigned char i;

    obex_lock();
    ret = 0;
    if (p != 0) {
        if (id == 0x46 || id == 0x4a || id == 0xcb || id == 0x4d || id == 0x4e || id == 0x50)
            goto fail;
        if ((id & 0xc0) == 0) {
            __asm__ ("" : "+r" (ret));
            if (len & 1)
                goto odd;
        }
        e = &obapp_pool2.e[p->f0d];
        if (id != 0x48) {
            ret = 0;
            if (len <= obex_room(e))
                goto search;
            goto out;
        }
        goto search;
odd:
        ret = 0;
        goto out;
found:
        e->hdr[i].id = id;
        e->hdr[i].data = data;
        e->hdr[i].len = len;
        ret = 1;
        goto out;
search:
        for (i = 0; i < 3; i++)
            if (e->hdr[i].id == 0)
                goto found;
fail:
        ret = 0;
    }
out:
    obex_unlock();
    return ret;
}
