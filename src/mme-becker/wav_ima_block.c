#include <string.h>

struct ima_state {
    int predictor;
    int index;
};

short wav_ima_decode(unsigned char nib, struct ima_state *s);

int wav_ima_block(unsigned char *buf, int len, short *out, int channels)
{
    struct ima_state s[2];
    short b0[8];
    short b1[8];
    unsigned char *src;
    int n;
    int i;
    int c;
    short *p;
    short *q;

    src = buf;
    n = 0;
    for (i = 0; i < channels; i++) {
        *out = src[1] << 8 | src[0];
        s[i].predictor = (unsigned short)*out;
        if (s[i].predictor & 0x8000)
            s[i].predictor -= 0x10000;
        s[i].index = src[2];
        if (s[i].index < 0)
            s[i].index = 0;
        else if (s[i].index > 88)
            s[i].index = 88;
        src += 4;
        out++;
        len -= 4;
        n += 2;
    }
    while (len > 0) {
        memset(b0, 0, sizeof(b0));
        memset(b1, 0, sizeof(b1));
        p = b0;
        q = b1;
        for (i = 0; i < 4; i++) {
            len--;
            c = *src++;
            *p++ = wav_ima_decode(c & 15, &s[0]);
            *p++ = wav_ima_decode(c >> 4 & 15, &s[0]);
            n += 4;
        }
        if (channels > 1) {
            for (i = 0; i < 4; i++) {
                len--;
                c = *src++;
                *q++ = wav_ima_decode(c & 15, &s[1]);
                *q++ = wav_ima_decode(c >> 4 & 15, &s[1]);
                n += 4;
            }
        }
        for (i = 0; i < 8; i++) {
            *out++ = b0[i];
            if (channels > 1)
                *out++ = b1[i];
        }
    }
    return n;
}
