#include <stdlib.h>
#include "gsm.h"

int GSMDecompress(unsigned char *src, int len, char *dst)
{
    int wav49 = 1;
    int frame_index = 0;
    char *out = dst;
    gsm g;

    g = gsm_create();
    if (g == NULL)
        return -1;
    gsm_option(g, GSM_OPT_WAV49, &wav49);
    gsm_option(g, GSM_OPT_FRAME_INDEX, &frame_index);
    while (len > 0) {
        len -= 33;
        gsm_decode(g, src, (gsm_signal *)out);
        src += 33;
        out += 320;
        if (len <= 0)
            break;
        gsm_decode(g, src, (gsm_signal *)out);
        src += 32;
        out += 320;
        len -= 32;
    }
    gsm_destroy(g);
    return out - dst;
}

int GSMDecompressPacket(gsm g, unsigned char *src, int len, char *dst)
{
    char *out = dst;

    while (len > 0) {
        len -= 33;
        gsm_decode(g, src, (gsm_signal *)out);
        src += 33;
        out += 320;
        if (len <= 0)
            break;
        gsm_decode(g, src, (gsm_signal *)out);
        src += 32;
        out += 320;
        len -= 32;
    }
    return out - dst;
}
