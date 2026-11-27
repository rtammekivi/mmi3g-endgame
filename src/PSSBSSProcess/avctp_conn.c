/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "avctp.h"

int avct_remove(struct avct_chan *c) __asm__("FUN_0821b154");
int avct_disconnect(struct avct_chan *c) __asm__("FUN_0821b274");
int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
void avctp_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_0821f8ec");
int avctp_free(struct avctp *c) __asm__("FUN_08222850");
int avctp_open(struct avctp *c, int a) __asm__("FUN_082228b4");

int avctp_unregister(struct avctp *c) __asm__("FUN_0821f728");
int avctp_connect(struct avctp *c, const unsigned char *addr) __asm__("FUN_0821f764");
int avctp_disconnect(struct avctp *c) __asm__("FUN_0821f7c0");
unsigned char avctp_allocLabel(struct avctp *c) __asm__("FUN_0821f7e4");

int avctp_unregister(struct avctp *c)
{
    int ret;

    if (c == 0)
        return 18;
    ret = avct_remove(&c->ch);
    if (ret == 0)
        avctp_free(c);
    return ret;
}

int avctp_connect(struct avctp *c, const unsigned char *addr)
{
    int ret = 18;

    if (c != 0) {
        ret = obex_linkAdd(&c->link, avctp_linkEvent);
        if (ret == 0) {
            ret = obex_linkOpen(&c->link, addr);
            if (ret == 0)
                ret = avctp_open(c, 0);
        }
    }
    return ret;
}

int avctp_disconnect(struct avctp *c)
{
    if (c == 0)
        return 18;
    return avct_disconnect(&c->ch);
}

unsigned char avctp_allocLabel(struct avctp *c)
{
    unsigned char n = 0;
    unsigned char l = (c->cur + 1) % 16;

    while (c->used[l] != 0 && n < 16) {
        n++;
        l = (l + 1) % 16;
    }
    c->used[l] = 1;
    c->cur = l;
    return l;
}
