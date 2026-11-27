/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

void avctp_kick(struct avctp *c) __asm__("FUN_0821f988");

int avctp_sendKey(struct avctp *c, unsigned short key, int press) __asm__("FUN_0821fc10");

int avctp_sendKey(struct avctp *c, unsigned short key, int press)
{
    int ret = 12;
    unsigned short last = 0;
    unsigned char tail;
    unsigned char count;
    unsigned char free;
    int n;

    if (c == 0)
        return 18;
    if (c->f0 != 0x110e)
        return 1;
    (void)&press;
    key &= 0xff7f;
    n = (c->ktail - c->khead + 15) % 15;
    tail = c->ktail;
    count = n;
    free = 14 - n;
    if (count != 0) {
        last = c->keys[(c->khead + count - 1) % 15];
        if (!(last & 0x80) && (key != (last & ~0x80) || press != 0)) {
            if (free == 0)
                goto full;
            last |= 0x80;
            c->keys[tail] = last;
            c->ktail++;
            c->ktail %= 15;
            free--;
            count++;
        }
    }
    if (press == 0 && (count == 0 || (count != 0 && last != key))) {
        if (free == 0)
            goto full;
        c->keys[c->ktail] = key;
        c->ktail++;
        c->ktail %= 15;
        free--;
    }
    if (free == 0)
        goto full;
    c->keys[c->ktail++] = key | (press ? 0 : 0x80);
    c->ktail %= 15;
    avctp_kick(c);
    ret = 2;
    goto out;
full:
    c->ktail = tail;
out:
    return ret;
}
