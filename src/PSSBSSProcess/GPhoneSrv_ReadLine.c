/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvIo {
    void *h;
    char pad4[0x30 - 0x4];
    int (*read)(void *h, char *buf, int len, int ch);
};

struct GPhoneSrv {
    void *phone;
    char pad4[0xc - 0x4];
    struct GPhoneSrvIo *io;
    char pad10[0x1c10 - 0x10];
    char rxBuf[4][0x401];
    unsigned int rxA[4];
    unsigned int rxB[4];
    unsigned int rxLen[4];
};

char *GPhoneSrv_Status(struct GPhoneSrv *d) __asm__("FUN_0815ab24");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, char **data, int len) __asm__("FUN_0815b2d0");

int GPhoneSrv_ReadLine(struct GPhoneSrv *d, char **line, unsigned int *len, int ch) __asm__("FUN_0815b488");

int GPhoneSrv_ReadLine(struct GPhoneSrv *d, char **line, unsigned int *len, int ch)
{
    char log[2][128];
    char *ptr;
    int ret = 0;
    int room;
    int n;
    char c;
    char *q;
    char *e;
    char *s;

    if (d == 0)
        return -9999;
    if (line == 0)
        ret = -201;
    else if (len == 0)
        ret = -202;
    else {
        *line = 0;
        *len = 0;
        room = 0x400 - d->rxA[ch];
        if (room > 0) {
            n = d->io->read(d->io->h, d->rxBuf[ch] + d->rxA[ch], room, ch);
            if (n > 0) {
                d->rxBuf[ch][d->rxA[ch] + n] = 0;
                ptr = d->rxBuf[ch] + d->rxA[ch];
                GPhoneSrv_SendData(d, 16, &ptr, n + 1);
                d->rxA[ch] += n;
            }
        }
        while (d->rxB[ch] < d->rxA[ch] && *len == 0) {
            c = d->rxBuf[ch][d->rxB[ch]++];
            switch (c) {
            case '\n':
                break;
            case '\r':
                if (d->rxLen[ch] != 0) {
                    d->rxBuf[ch][d->rxLen[ch]] = 0;
                    q = log[0];
                    s = GPhoneSrv_Status(d);
                    for (e = q + 127; q < e && *s; )
                        *q++ = *s++;
                    for (s = d->rxBuf[ch]; q < log[0] + 127 && *s; )
                        *q++ = *s++;
                    *q = 0;
                    *len = d->rxLen[ch];
                    *line = d->rxBuf[ch];
                    ptr = d->rxBuf[ch];
                    GPhoneSrv_SendData(d, 15, &ptr, *len + 1);
                    d->rxLen[ch] = 0;
                }
                if (d->rxB[ch] < d->rxA[ch] && d->rxBuf[ch][d->rxB[ch]] == '\n')
                    d->rxB[ch]++;
                break;
            case 0:
                c = 0x80;
            default:
                d->rxBuf[ch][d->rxLen[ch]++] = c;
                if (d->rxLen[ch] > 0x3ff) {
                    d->rxBuf[ch][d->rxLen[ch]] = 0;
                    q = log[1];
                    s = GPhoneSrv_Status(d);
                    for (e = q + 127; q < e && *s; )
                        *q++ = *s++;
                    for (s = d->rxBuf[ch]; q < log[1] + 127 && *s; )
                        *q++ = *s++;
                    *q = 0;
                    *len = d->rxLen[ch];
                    *line = d->rxBuf[ch];
                    ptr = d->rxBuf[ch];
                    GPhoneSrv_SendData(d, 15, &ptr, *len + 1);
                    d->rxLen[ch] = 0;
                }
            }
            if (d->rxLen[ch] == 2 && d->rxBuf[ch][0] == '>' && d->rxBuf[ch][1] == ' ') {
                d->rxBuf[ch][d->rxLen[ch]] = 0;
                q = log[1];
                s = GPhoneSrv_Status(d);
                for (e = q + 127; q < e && *s; )
                    *q++ = *s++;
                for (s = d->rxBuf[ch]; q < log[1] + 127 && *s; )
                    *q++ = *s++;
                *q = 0;
                *len = d->rxLen[ch];
                *line = d->rxBuf[ch];
                ptr = d->rxBuf[ch];
                GPhoneSrv_SendData(d, 15, &ptr, *len + 1);
                d->rxLen[ch] = 0;
            }
        }
        if (d->rxB[ch] >= d->rxA[ch]) {
            d->rxA[ch] = d->rxLen[ch];
            d->rxB[ch] = d->rxLen[ch];
        } else
            ret = d->rxA[ch] - d->rxB[ch];
    }
    return ret;
}
