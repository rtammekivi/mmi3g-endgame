/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xb0];
    int type;
    unsigned int oa;
    unsigned int idx[13];
};

struct SmsAddr {
    unsigned char len;
    unsigned char type;
    unsigned char digits[10];
};

struct SmsTs {
    int f[7];
};

struct SmsUd {
    int udl;
    int udhi;
    int dcs;
    unsigned char data[160];
    unsigned int len;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int SmsPdu_PutOctet(unsigned char c, unsigned char *out) __asm__("FUN_081597f4");
int SmsPdu_EncodeBcd(unsigned char v, unsigned char *out) __asm__("FUN_08159808");

int SmsPdu_EncodeDeliver(struct SmsPdu *pdu, const unsigned char *sca, int mms, int sri, int rp,
                         const struct SmsAddr *oa, int pid, const struct SmsTs *ts, const struct SmsUd *ud)
    __asm__("FUN_08159848");

int SmsPdu_EncodeDeliver(struct SmsPdu *pdu, const unsigned char *sca, int mms, int sri, int rp,
                         const struct SmsAddr *oa, int pid, const struct SmsTs *ts, const struct SmsUd *ud)
{
    int ret = 0;
    unsigned int i;

    if (pdu == 0) {
        ret = -1;
    } else {
        pdu->len = 0xb0;
        if (sca == 0) {
            pdu->buf[0] = ret;
            i = 1;
        } else {
            pdu->buf[0] = sca[0];
            pdu->buf[1] = sca[1];
            StarRec_PAL_memcpy(&pdu->buf[2], sca + 2, sca[0] - 2);
            i = sca[0] + 1;
        }
        pdu->buf[i] = 0;
        if (mms < 0)
            pdu->buf[i] = 4;
        else
            pdu->buf[i] = mms & 4;
        if (sri >= 0)
            pdu->buf[i] |= sri & 0x20;
        pdu->buf[i] |= ud->udhi & 0x40;
        if (rp >= 0)
            pdu->buf[i] |= rp & 0x80;
        i++;
        if (oa == 0) {
            pdu->buf[i++] = 0;
        } else {
            pdu->buf[i++] = oa->len;
            pdu->buf[i++] = oa->type;
            StarRec_PAL_memcpy(&pdu->buf[i], oa->digits, oa->len / 2);
            i += oa->len / 2;
        }
        if (pid < 0)
            pdu->buf[i++] = 0;
        else
            SmsPdu_PutOctet(pid, &pdu->buf[i++]);
        SmsPdu_PutOctet(ud->dcs, &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[5], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[4], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[3], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[2], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[1], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[0], &pdu->buf[i++]);
        SmsPdu_EncodeBcd(ts->f[6], &pdu->buf[i++]);
        SmsPdu_PutOctet(ud->udl, &pdu->buf[i++]);
        StarRec_PAL_memcpy(&pdu->buf[i], ud->data, ud->len);
        i += ud->len;
        pdu->buf[i] = 0;

        {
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
            if ((b & 3) == 0)
                pdu->type = 4;
            else
                pdu->type = 7;
            switch (pdu->type) {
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
