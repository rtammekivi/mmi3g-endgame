/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xdc];
    int scts;
};

struct SmsTime {
    int sec;
    int min;
    int hour;
    int day;
    int month;
    int year;
    int tz;
};

void *StarRec_PAL_memset(void *s, int c, unsigned int n) __asm__("FUN_08047174");
int SmsPdu_DecodeBcd(unsigned char octet) __asm__("FUN_0815a24c");

int SmsPdu_GetTimestamp(struct SmsPdu *pdu, struct SmsTime *t) __asm__("FUN_0815a280");

int SmsPdu_GetTimestamp(struct SmsPdu *pdu, struct SmsTime *t)
{
    int ret = 0;
    unsigned char *p;

    if (pdu == 0)
        return -1;
    if (t == 0) {
        ret = -1;
    } else {
        StarRec_PAL_memset(t, 0, sizeof(*t));
        if (pdu->scts != 0) {
            p = &pdu->buf[pdu->scts];
            t->year = SmsPdu_DecodeBcd(*p++) + 2000;
            t->month = SmsPdu_DecodeBcd(*p++);
            t->day = SmsPdu_DecodeBcd(*p++);
            t->hour = SmsPdu_DecodeBcd(*p++);
            t->min = SmsPdu_DecodeBcd(*p++);
            t->sec = SmsPdu_DecodeBcd(*p++);
            t->tz = SmsPdu_DecodeBcd(*p & 0xf7);
            if (*p & 8)
                t->tz = -t->tz;
            t->tz *= 15;
        }
    }
    return ret;
}
