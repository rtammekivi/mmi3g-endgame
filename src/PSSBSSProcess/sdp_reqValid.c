/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
int sdp_uuidListValid(unsigned char *p, unsigned short max) __asm__("FUN_081fa508");
int sdp_attrListValid(unsigned char *p, unsigned short max) __asm__("FUN_081fa598");

int sdp_reqValid(unsigned char pdu, unsigned char *p, unsigned short len, unsigned char *cs, unsigned short hdr, unsigned char mode) __asm__("FUN_081fa680");

int sdp_reqValid(unsigned char pdu, unsigned char *p, unsigned short len, unsigned char *cs, unsigned short hdr, unsigned char mode)
{
    unsigned short t;
    unsigned int off;
    unsigned char c;
    int n;
    register unsigned char *q __asm__("r9");

    switch (pdu) {
    case 2:
        if (len + hdr <= 7)
            goto gy_0;
        { register int r __asm__("r5") = len; if (mode == 0xff) r -= 3; else r = len - 2; n = r; }
        if (!sdp_uuidListValid(p, n))
            goto gy_0;
        off = sdp_deLen(p, &t);
        off += t;
        if (bt_getBE16(p + off) == 0)
            goto gy_0;
        off += 2;
        break;
    case 4:
        if (len + hdr <= 11)
            goto gy_0;
        t = bt_getBE16(p + 4);
        if (t <= 6)
            goto gy_0;
        { register int r __asm__("r5") = len; if (mode == 0xff) r -= 7; else r = len - 6; n = r; }
        { register unsigned char *b __asm__("r4") = p; if (__builtin_expect(!sdp_attrListValid(b + 6, n), 0)) goto gy_0; }
        { register unsigned char *b __asm__("r4") = p; off = sdp_deLen(b + 6, &t); }
        off += t;
        off += 6;
        break;
    case 6:
        if (len + hdr <= 12)
            goto gy_0;
        { register int r __asm__("r5") = len; if (mode == 0xff) r -= 3; else r = len - 2; n = r; }
        if (__builtin_expect(!sdp_uuidListValid(p, n), 0))
            goto gy_0;
        off = sdp_deLen(p, &t);
        off += t;
        q = p + off;
        t = bt_getBE16(q);
        if (t <= 6)
            goto gy_0;
        { register int r __asm__("r5") = len; if (mode == 0xff) { r -= off; r -= 3; } else { r -= off; r -= 2; } n = r; }
        if (__builtin_expect(!sdp_attrListValid(q + 2, n), 0))
            goto gy_0;
        { register unsigned char *b __asm__("r4") = p + off; off += sdp_deLen(b + 2, &t); }
        off += t;
        off += 2;
        break;
    default:
        goto gy_0;
    }
    if (mode == 0xff) {
        c = p[off];
        off += c + 1;
    } else {
        c = *cs;
        if (c != hdr - 1)
            goto gy_0;
    }
    if (len < off)
        goto gy_0;
    switch (mode) {
    case 0:
        if (c != 0)
            goto gy_0;
        break;
    case 1:
        if (c == 0)
            goto gy_0;
        break;
    }
    return 1;
gy_0:
    return 0;
}
