/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xb0];
    int type;
    unsigned int oa;
    unsigned int idx[13];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int SmsPdu_HexDigit(char c) __asm__("FUN_08159b88");

int SmsPdu_InitString(struct SmsPdu *pdu, const char *str, int mt) __asm__("FUN_08159bcc");

int SmsPdu_InitString(struct SmsPdu *pdu, const char *str, int mt)
{
    int ret = 0;
    char dbg[101];
    const char *s;
    unsigned int j;
    register int hi __asm__("r11");
    register int lo __asm__("r3");

    if (pdu == 0)
        return -1;
    if (str == 0)
        ret = -1;
    else {
        if (*str == 'R') {
            mt = 0;
            str++;
        } else if (*str == 'T') {
            mt = 1;
            str++;
        }
        s = str;
        j = 0;
        dbg[j++] = mt ? 'T' : 'R';
        dbg[j++] = 'x';
        while (*s) {
            if (j > 99) {
                dbg[100] = 0;
                j = 2;
            }
            dbg[j] = *s++;
            j++;
        }
        dbg[j] = 0;
        StarRec_PAL_memset(pdu, 0, sizeof(*pdu));
        while (*str) {
            hi = SmsPdu_HexDigit(*str++);
            lo = SmsPdu_HexDigit(*str++);
            if (hi < 0 || lo < 0) {
                ret = -3;
                pdu->len = 0;
                break;
            }
            if (pdu->len >= 0xb0) {
                pdu->len = 0xb0;
                break;
            }
            {
                register int v __asm__("r0") = hi;
                pdu->buf[pdu->len] = lo | v << 4;
            }
            pdu->len++;
        }
        if (ret == 0) {
            unsigned int k;
            unsigned char b;
            unsigned char c = pdu->buf[0];
            if (c == 0)
                k = 1;
            else if (pdu->buf[1] & 0x80)
                k = c + 1;
            else
                k = 0;
            b = pdu->buf[k];
            pdu->idx[4] = k++;
            switch ((unsigned int)(b & 3)) {
            case 0:
                pdu->type = mt ? 1 : 4;
                break;
            case 1:
                pdu->type = mt ? 2 : 5;
                break;
            case 2:
                pdu->type = mt ? 3 : 6;
                break;
            default:
                pdu->type = 7;
                break;
            }
            switch (pdu->type) {
            case 1:
                if (pdu->buf[k] & 0x80)
                    pdu->idx[3] = k++;
                b = pdu->buf[k];
                pdu->idx[7] = k++;
                if (b & 1)
                    pdu->idx[8] = k++;
                if (b & 2)
                    pdu->idx[1] = k++;
                if (b & 4)
                    pdu->idx[11] = k;
                break;
            case 2:
                pdu->idx[6] = k++;
                b = pdu->buf[k];
                pdu->oa = k++;
                k += (b + 1u) / 2 + 1;
                pdu->idx[8] = k++;
                pdu->idx[1] = k++;
                if (pdu->buf[pdu->idx[4]] & 8)
                    b = 7;
                else if (pdu->buf[pdu->idx[4]] & 0x10)
                    b = 1;
                else
                    b = 0;
                pdu->idx[12] = k;
                k += b;
                pdu->idx[11] = k;
                break;
            case 3:
                pdu->idx[6] = k++;
                pdu->idx[8] = k++;
                pdu->idx[0] = k++;
                pdu->idx[5] = k++;
                b = pdu->buf[k];
                pdu->oa = k++;
                pdu->idx[11] = k + (b + 1u) / 2 + 1;
                break;
            case 4:
            case 7:
                b = pdu->buf[k];
                pdu->oa = k++;
                k += (b + 1u) / 2 + 1;
                pdu->idx[8] = k++;
                pdu->idx[1] = k++;
                pdu->idx[9] = k;
                k += 7;
                pdu->idx[11] = k;
                break;
            case 5:
                if (pdu->buf[k] & 0x80)
                    pdu->idx[3] = k++;
                b = pdu->buf[k];
                pdu->idx[7] = k++;
                pdu->idx[9] = k;
                k += 7;
                if (b & 1)
                    pdu->idx[8] = k++;
                if (b & 2)
                    pdu->idx[1] = k++;
                if (b & 4)
                    pdu->idx[11] = k;
                break;
            case 6:
                pdu->idx[6] = k++;
                b = pdu->buf[k];
                pdu->oa = k++;
                k += (b + 1u) / 2 + 1;
                pdu->idx[9] = k;
                k += 7;
                pdu->idx[2] = k;
                k += 7;
                pdu->idx[10] = k++;
                if (pdu->buf[k] == 0xff)
                    pdu->len = k;
                if (k < pdu->len) {
                    b = pdu->buf[k];
                    pdu->idx[7] = k++;
                } else
                    b = 0;
                if (b & 1)
                    pdu->idx[8] = k++;
                if (b & 2)
                    pdu->idx[1] = k++;
                if (b & 4)
                    pdu->idx[11] = k;
                break;
            }
        }
        if (pdu->oa > pdu->len)
            pdu->oa = 0;
        if (pdu->idx[0] > pdu->len)
            pdu->idx[0] = 0;
        if (pdu->idx[1] > pdu->len)
            pdu->idx[1] = 0;
        if (pdu->idx[2] > pdu->len)
            pdu->idx[2] = 0;
        if (pdu->idx[3] > pdu->len)
            pdu->idx[3] = 0;
        if (pdu->idx[4] > pdu->len)
            pdu->idx[4] = 0;
        if (pdu->idx[5] > pdu->len)
            pdu->idx[5] = 0;
        if (pdu->idx[6] > pdu->len)
            pdu->idx[6] = 0;
        if (pdu->idx[7] > pdu->len)
            pdu->idx[7] = 0;
        if (pdu->idx[8] > pdu->len)
            pdu->idx[8] = 0;
        if (pdu->idx[9] > pdu->len)
            pdu->idx[9] = 0;
        if (pdu->idx[10] > pdu->len)
            pdu->idx[10] = 0;
        if (pdu->idx[11] > pdu->len)
            pdu->idx[11] = 0;
        if (pdu->idx[12] > pdu->len)
            pdu->idx[12] = 0;
    }
    return ret;
}
