/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"
#include "obapp.h"

int obex_put(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3fe8");
unsigned short obex_space(void *o) __asm__("FUN_081e4018");
int obex_putRaw(void *o, unsigned char id, void *data, unsigned short len) __asm__("FUN_081e3f14");
int obex_putByte(void *o, unsigned char id, unsigned char val) __asm__("FUN_081e3e04");
int obex_putU32(void *o, unsigned char id, unsigned val) __asm__("FUN_081e3e84");
unsigned int bt_getBE32(unsigned char *p) __asm__("FUN_081ea03e");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

int obapp_srvNext(struct obapp_ent2 *e, unsigned short *len) __asm__("FUN_08224580");

int obapp_srvNext(struct obapp_ent2 *e, unsigned short *len)
{
    int ret = 1;
    unsigned char i;
    unsigned char j;
    unsigned short n = 0;
    unsigned int v;
    unsigned char id;

    *len = n;
    for (i = 0; i < 3; i++) {
        id = e->hdr[i].id;
        if (id != 0) {
            switch (id & 0xc0) {
            case 0x00:
                if (e->hdr[i].len > 2)
                    ret = obex_put(e, id, e->hdr[i].data, e->hdr[i].len);
                else
                    ret = obex_put(e, id, 0, 0);
                break;
            case 0x40:
                if (e->st.mode == 5 && e->hdr[i].id == 0x48) {
                    if (e->hdr[i].len < obex_space(e) - 3)
                        n = e->hdr[i].len;
                    else
                        n = obex_space(e) - 3;
                } else
                    n = e->hdr[i].len;
                ret = obex_putRaw(e, e->hdr[i].id, e->hdr[i].data, n);
                if (ret == 1 && e->st.mode == 5 && e->hdr[i].id == 0x48) {
                    if (e->hdr[i].len - n > 0) {
                        e->hdr[i].len -= n;
                        e->hdr[i].data = (char *)e->hdr[i].data + n;
                        *len = e->hdr[i].len;
                    } else {
                        *len = e->hdr[i].len;
                        i++;
                    }
                    goto out;
                }
                break;
            case 0x80:
                ret = obex_putByte(e, id, *(unsigned char *)e->hdr[i].data);
                break;
            case 0xc0:
                v = bt_getBE32(e->hdr[i].data);
                ret = obex_putU32(e, e->hdr[i].id, v);
                break;
            }
            if (ret == 0) {
                bt_memset(&e->hdr[i], 0, 12);
                return 0;
            }
        }
    }
out:
    if (ret == 1)
        for (j = 0; j < i; j++)
            bt_memset(&e->hdr[j], 0, 12);
    return ret;
}
