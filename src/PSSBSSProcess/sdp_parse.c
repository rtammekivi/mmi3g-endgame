/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sdp_pst {
    unsigned char st;
    char pad45;
    unsigned short remain;
    int seq;
    unsigned short attr;
    char pad4e[2];
    int list;
    int cnt;
    int left;
    unsigned char hdr[17];
    unsigned char need;
    unsigned char have;
    unsigned char more;
};

struct sdp_parser {
    char pad0[0x1c];
    unsigned char *cont;
    unsigned char contLen;
    char pad21[3];
    unsigned char *buf;
    unsigned short len;
    unsigned short attrId;
    unsigned short uuid;
    unsigned char mode;
    char pad2f;
    int type;
    unsigned short vlen;
    char pad36[2];
    unsigned char *val;
    unsigned char *rest;
    unsigned short restLen;
    char pad42[2];
    struct sdp_pst ps;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int sdp_deSizeIdx(unsigned char b) __asm__("FUN_081fa840");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int sdp_uuidCmp(unsigned char *a, unsigned short alen, unsigned char *b, unsigned short blen) __asm__("FUN_081fa8c8");
void bt_ldevSdpSvc(struct sdp_parser *s) __asm__("FUN_081efdcc");

int sdp_parse(struct sdp_parser *s) __asm__("FUN_081f7f48");

#define SDP_NEXT_ST(s) \
    if ((s)->ps.seq == 0 || (s)->ps.list == 0) \
        (s)->ps.st = 1; \
    else \
        (s)->ps.st = 4

int sdp_parse(struct sdp_parser *s)
{
    int ret = 1;
    unsigned char *p;
    unsigned short n;
    unsigned short d;
    unsigned char k;
    unsigned char i;
    unsigned char t;
    int sza, szb, szc, v, one;
    unsigned short hl;
    unsigned char be[2];
    struct sdp_pst save;

    if (s == 0 || s->buf == 0 || s->len == 0)
        return 18;
    if (s->mode == 1) {
        if (s->ps.more != 1 || s->rest == 0 || s->restLen == 0 || s->rest + s->restLen != s->buf + s->len)
            return 18;
    }
    if (s->mode == 2 && s->ps.more != 2)
        return 18;
    if (s->mode == 1) {
        p = s->rest;
        n = s->restLen;
    } else {
        n = s->len;
        p = s->buf;
        s->rest = 0;
        s->restLen = 0;
    }
    s->cont = 0;
    s->contLen = 0;
    s->vlen = 0;
    s->val = 0;
    if (s->mode != 2)
        s->type = 0;
    bt_memcpy(&save, &s->ps, sizeof(save));
    if (s->mode == 0) {
        bt_memset(&s->ps, 0, sizeof(s->ps));
        s->ps.have = 0;
        s->ps.st = 1;
        s->ps.need = 1;
    }
    if (s->mode != 1) {
        if (n <= 2)
            goto out;
        s->ps.remain = bt_getBE16(p);
        p += 2;
        n -= 2;
    }
    s->ps.more = 0;
    while (s->ps.remain) {
        d = s->ps.need - s->ps.have;
        if (d < n)
            k = s->ps.need - s->ps.have;
        else
            k = n;
        for (i = s->ps.have; k; k--, i++) {
            if (s->ps.remain == 0)
                goto end;
            s->ps.remain--;
            if (s->ps.seq)
                s->ps.seq--;
            if (s->ps.list)
                s->ps.list--;
            s->ps.hdr[i] = *p++;
            n--;
            s->ps.have++;
        }
        if (s->ps.have != s->ps.need)
            continue;
        switch (s->ps.st) {
        case 1:
            if (s->ps.need != 1)
                goto out;
            sza = sdp_deSizeIdx(s->ps.hdr[0]);
            s->ps.need = sza;
            if ((s->ps.hdr[0] & 0xf8) == 0x30) {
                s->ps.st = 2;
            } else {
                if (sza != 1)
                    goto out;
                s->ps.need = sdp_deLen(s->ps.hdr, &hl);
                s->ps.st = 3;
            }
            break;
        case 2:
            if ((unsigned char)(s->ps.need - 2) > 1 && s->ps.need != 5)
                goto out;
            s->ps.seq = sdp_deLen(s->ps.hdr, &hl);
            s->ps.need = 1;
            s->ps.st = 1;
            break;
        case 3:
            if (s->ps.need != 2)
                goto out;
            s->ps.attr = bt_getBE16(s->ps.hdr);
            if (s->ps.attr == s->attrId && s->uuid == 0) {
                ret = 0;
                s->ps.st = 8;
            } else {
                s->ps.st = 4;
            }
            s->ps.need = 1;
            break;
        case 4:
            if (s->ps.need != 1)
                goto out;
            szb = sdp_deSizeIdx(s->ps.hdr[0]);
            s->ps.need = szb;

            if ((s->ps.hdr[0] & 0xf8) == 0x30 || (s->ps.hdr[0] & 0xf8) == 0x20 || (s->ps.hdr[0] & 0xf8) == 0x40 || (s->ps.hdr[0] & 0xf8) == 0x38) {
                s->ps.st = 5;
            } else {
                if (szb != 1)
                    goto out;
                s->ps.need = sdp_deLen(s->ps.hdr, &hl) + 1;
                if (s->ps.need > 17)
                    goto out;
                s->ps.st = 6;
            }
            break;
        case 5:
            if ((unsigned char)(s->ps.need - 2) > 1 && s->ps.need != 5)
                goto out;
            if (s->ps.list == 0)
                s->ps.list = sdp_deLen(s->ps.hdr, &hl);

            s->ps.st = 4;
            if ((s->ps.hdr[0] & 0xf8) == 0x20 || (s->ps.hdr[0] & 0xf8) == 0x40 || (s->ps.hdr[0] & 0xf8) == 0x38) {
                s->ps.cnt = sdp_deLen(s->ps.hdr, &hl);
                if (s->ps.cnt)
                    s->ps.st = 7;
                else
                    SDP_NEXT_ST(s);
            }
            s->ps.need = 1;
            break;
        case 6:
            SDP_NEXT_ST(s);
            if (s->ps.attr == s->attrId && (s->ps.hdr[0] & 0xf8) == 0x18) {
                bt_putBE16(be, s->uuid);
                if (sdp_uuidCmp(&s->ps.hdr[1], s->ps.need - 1, be, 2)) {
                    ret = 0;
                    s->ps.st = 8;
                }
            }
            s->ps.need = 1;
            break;
        case 7:
            if (s->ps.need != 1)
                goto out;
            if (--s->ps.cnt == 0)
                SDP_NEXT_ST(s);
            break;
        case 8:
            szc = sdp_deSizeIdx(s->ps.hdr[0]);
            s->ps.need = szc;

            if ((s->ps.hdr[0] & 0xf8) == 0x30 || (s->ps.hdr[0] & 0xf8) == 0x40 || (s->ps.hdr[0] & 0xf8) == 0x20 || (s->ps.hdr[0] & 0xf8) == 0x38) {
                s->ps.st = 9;
            } else {
                one = szc;
                if (szc != 1) {
                    ret = 1;
                    goto out;
                }
                szc = sdp_deLen(s->ps.hdr, &hl);
                s->type = szc;
                s->ps.need = one;
                s->ps.left = szc;
                s->ps.st = 10;
            }
            break;
        case 9:
            if ((unsigned char)(s->ps.need - 2) > 1 && s->ps.need != 5) {
                ret = 1;
                goto out;
            }
            v = sdp_deLen(s->ps.hdr, &hl);
            s->ps.left = v;
            s->type = v;
            s->ps.need = 1;
            s->ps.st = 10;
            if (s->ps.left == 0) {
                ret = 0;
                goto out;
            }
            break;
        case 10:
            if (s->val == 0)
                s->val = p - 1;
            s->vlen += s->ps.need;
            s->ps.left -= s->ps.need;
            if (s->ps.left == 0) {
                ret = 0;
                goto out;
            }
            break;
        }
        if (s->ps.st != 2 && s->ps.st != 5 && s->ps.st != 6 && s->ps.st != 9)
            s->ps.have = 0;
    }
end:
    if (n == 0) {
        ret = 1;
        goto out;
    }
    s->cont = p;
    s->contLen = *p + 1;
    if (s->contLen != n) {
        ret = 1;
        goto out;
    }
    n -= s->contLen;
    if (s->contLen > 1) {
        s->ps.more = 2;
        ret = 24;
    } else {
        s->cont = 0;
        s->contLen = 0;
    }
out:
    if (ret == 1) {
        bt_memcpy(&s->ps, &save, sizeof(save));
    } else if (ret == 0) {
        s->ps.have = 0;
        s->ps.need = 1;
        SDP_NEXT_ST(s);
        s->rest = p;
        s->restLen = n;
        if (n)
            s->ps.more = 1;
        bt_ldevSdpSvc(s);
    }
    return ret;
}
