/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sdp_deLen(unsigned char *p, unsigned short *hlen) __asm__("FUN_081fa344");
int bt_sdpUuidMatch(unsigned char *p, unsigned short n, void *ctx, unsigned short a) __asm__("FUN_081fa8c8");

int bt_sdpWalk(unsigned char *p, void *ctx, unsigned short a, unsigned short depth) __asm__("FUN_081f8e9c");

int bt_sdpWalk(unsigned char *p, void *ctx, unsigned short a, unsigned short depth)
{
    unsigned short hlen;
    unsigned char *q;
    unsigned int n;
    unsigned int i;

    if (depth > 4)
        return 0;
    switch (*p & 0xf8) {
    case 0x18:
        n = sdp_deLen(p, &hlen);
        return bt_sdpUuidMatch(p + 1, n, ctx, a);
    case 0x30:
    case 0x38:
        n = sdp_deLen(p, &hlen);
        q = p + hlen;
        for (i = 0; i < n; i += hlen) {
            if (bt_sdpWalk(q + i, ctx, a, depth + 1))
                return 1;
            i += sdp_deLen(q + i, &hlen);
        }
        break;
    }
    return 0;
}


